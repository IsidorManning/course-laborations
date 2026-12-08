#!/usr/bin/env python3
"""Search-only mode: browse a ZIM file the way kiwix-serve does.

No language model and no embedding model are involved. A query gives you:

  * a paged list of full-text matches (10 per page) with a snippet taken from the part of the
    article that actually contains your words (matched words in bold) and the article's word count
  * "page title matches": articles whose TITLE matches what you typed (like Kiwix's suggestions)
  * more alternatives to try when searching:
      - "Did you mean ..."    spelling suggestion built from the ZIM's own titles
      - match modes           all words / exact phrase / any word
      - single-word searches  one chip per important word of the query
      - related titles        other articles whose titles look like the query
  * graceful fallback: if no article contains ALL words (or the query is a whole question such as
    "Who is the prime minister of Sweden?"), the search is relaxed step by step
    (keywords only -> any word) and the page tells you what it did.

The result is a JSON-ready dict consumed by ``index.html`` (``/api/search``).
"""

import difflib
import html as htmllib
import logging
import re
import time
from dataclasses import dataclass, field
from typing import Any, NamedTuple

from cesa_rag.core.caching import BoundedCache
from cesa_rag.core.errors import ZimQueryError
from cesa_rag.core.text_utils import SEARCH_STOPWORDS, fold, is_special_title, stem, words_of
from cesa_rag.core.timing import TimingStep
from cesa_rag.zim.repository import ArticleRepository, Entry

logger = logging.getLogger(__name__)

# --- regexes for a quick-and-light HTML -> text (no BeautifulSoup needed) -------------------
_DROP = re.compile(r"<(script|style|table|figure|nav|aside|noscript|sup|math)\b.*?</\1\s*>", re.S | re.I)
_BLOCK = re.compile(r"<(p|li)\b[^>]*>(.*?)</\1\s*>", re.S | re.I)
_TAG = re.compile(r"<[^>]+>")
_REF = re.compile(r"\[\s*(?:\d+|note \d+|citation needed)\s*\]", re.I)
_WORD = re.compile(r"\w+", re.U)
MAX_HTML = 1_500_000        # bytes of an article that are read to build a snippet / word count
MATCH_MODES = ("all", "phrase", "any")
MAX_PAGES = 50
MAX_TITLE_MATCHES = 3
MAX_RELATED = 8
MAX_SUGGESTION_CACHE = 256


def _clean(fragment: str) -> str:
    """HTML fragment -> plain text without reference markers."""
    text = htmllib.unescape(_TAG.sub(" ", fragment))
    return re.sub(r"\s+", " ", _REF.sub("", text)).strip()


class SearchDocument(NamedTuple):
    """Text of an article used for snippets.

    Attributes:
        title: Article title.
        paragraphs: Paragraph texts.
        words: Word count of the article.
    """

    title: str
    paragraphs: list[str]
    words: int


@dataclass
class _FulltextPage:
    """Outcome of the full-text stage for one page of results."""

    paths: list[str]
    total: int
    match: str
    used: str
    relaxed: bool = False
    notes: list[str] = field(default_factory=list)


class ZimSearch:
    """Kiwix-style search over an archive.

    Args:
        repository: Archive access.
    """

    PER_PAGE = 10
    ANY_POOL = 40           # results fetched per word in "any word" mode

    def __init__(self, repository: ArticleRepository) -> None:
        self._repository = repository
        self._docs: BoundedCache[str, SearchDocument | None] = BoundedCache(200)
        self._any: BoundedCache[tuple[str, ...], list[str]] = BoundedCache(16)   # "any word" results, paged in memory
        # Suggestion searches are used by title matching, typo correction and related
        # titles.  Keeping their bounded results avoids reopening the same libzim
        # suggestion index for repeated searches in this process.
        self._suggestions: BoundedCache[tuple[str, int], list[str]] = BoundedCache(MAX_SUGGESTION_CACHE)

    # ------------------------------------------------------------------ archive access
    def _suggest(self, query: str, limit: int = 10) -> list[str]:
        if not query.strip():
            return []
        key = (query, limit)
        if key in self._suggestions:
            return self._suggestions.get(key) or []
        paths = self._repository.suggest(query, limit)
        self._suggestions.put(key, paths)
        return paths

    def _fulltext(self, query: str, offset: int, count: int) -> tuple[list[str], int]:
        """``(paths, estimated total)``; retries once without punctuation if the query parser objects."""
        if not query.strip():
            return [], 0
        try:
            return self._repository.fulltext(query, offset, count)
        except ZimQueryError:
            cleaned = re.sub(r"[^\w\s]", " ", query)
            if not cleaned.strip() or cleaned == query:
                raise
            logger.debug("Retrying full-text search without punctuation: %r", query)
            return self._repository.fulltext(cleaned, offset, count)

    def _entry(self, path: str) -> Entry | None:
        """Redirect-followed entry, or None for missing entries and special namespaces."""
        entry = self._repository.resolve(path)
        if entry is None or is_special_title(entry.title):
            return None
        return entry

    def _doc(self, entry: Entry) -> SearchDocument | None:
        """Paragraphs and word count of an HTML article, cached; None for non-HTML entries."""
        if entry.path in self._docs:
            return self._docs.get(entry.path)
        raw = self._repository.read_html(entry, MAX_HTML)
        doc = None
        if raw is not None:
            text = _DROP.sub(" ", raw.decode("utf-8", errors="replace"))
            blocks = [(m.group(1).lower(), _clean(m.group(2))) for m in _BLOCK.finditer(text)]
            paragraphs = [t for k, t in blocks if k == "p" and len(t) >= 40] or [t for _, t in blocks if len(t) >= 25]
            words = sum(len(_WORD.findall(t)) for _, t in blocks)
            doc = SearchDocument(entry.title, paragraphs, words)
        self._docs.put(entry.path, doc)
        return doc

    # ------------------------------------------------------------------ snippets
    @staticmethod
    def _term_re(terms: list[str]) -> re.Pattern | None:
        if not terms:
            return None
        alternatives = "|".join(re.escape(t) for t in sorted(terms, key=len, reverse=True))
        return re.compile(rf"\b(?:{alternatives})(?:s|es)?\b", re.I | re.U)

    def snippet(self, paragraphs: list[str], terms: list[str], phrase: str | None = None, width: int = 320) -> str:
        """Best passage for the query as safe HTML, with matched words in ``<b>``.

        Args:
            paragraphs: Article paragraphs.
            terms: Words to highlight.
            phrase: The whole query (folded); paragraphs containing it are preferred.
            width: Snippet length in characters.

        Returns:
            Escaped HTML.
        """
        if not paragraphs:
            return ""
        pattern = self._term_re(terms)
        best, best_score = paragraphs[0], -1.0
        if pattern:
            for i, paragraph in enumerate(paragraphs[:80]):
                found = {m.group(0).lower().rstrip("s") for m in pattern.finditer(paragraph)}
                score = len(found) * 1000 - i
                if phrase and phrase in fold(paragraph):
                    score += 500
                if score > best_score:
                    best, best_score = paragraph, score
        text, start = best, 0
        if len(text) > width:
            match = pattern.search(text) if pattern else None
            if match and match.start() > width // 2:
                start = max(0, match.start() - width // 3)
                cut = text.find(" ", start)
                start = cut + 1 if 0 <= cut < match.start() else start
            text = text[start:start + width]
            if start + width < len(best):
                text = text.rsplit(" ", 1)[0] if " " in text else text
        out = htmllib.escape(text)
        if pattern:
            out = pattern.sub(lambda m: f"<b>{m.group(0)}</b>", out)
        return ("&hellip; " if start else "") + out + (" &hellip;" if start + len(text) < len(best) else "")

    # ------------------------------------------------------------------ query analysis
    @staticmethod
    def _terms(query: str) -> list[str]:
        """Important words of the query (stop words removed unless that would leave nothing)."""
        words = [w for w in re.findall(r"\w+", query.replace('"', " "), flags=re.U) if len(w) > 1 or w.isdigit()]
        keep = [w for w in words if fold(w) not in SEARCH_STOPWORDS]
        result, seen = [], set()
        for word in keep or words:
            if fold(word) not in seen:
                seen.add(fold(word))
                result.append(word)
        return result

    def _correct(self, terms: list[str]) -> str | None:
        """'Did you mean': replace words that look like typos by the closest word used in ZIM titles."""
        fixed, changed = [], False
        for word in terms:
            folded = fold(word)
            if len(folded) < 4 or folded.isdigit():
                fixed.append(word)
                continue
            vocabulary: set[str] = set()
            # Keep the lookup order stable; a set here made the chosen correction
            # depend on hash iteration order when both prefixes had candidates.
            for prefix in (folded[:3], folded[:4]):
                for path in self._suggest(prefix, 40):
                    entry = self._repository.get_entry(path)
                    if entry is not None:
                        vocabulary.update(words_of(entry.title))
            if folded in vocabulary or not vocabulary:
                fixed.append(word)
                continue
            close = difflib.get_close_matches(folded, sorted(vocabulary), n=1, cutoff=0.75)
            if close and close[0] != folded:
                fixed.append(close[0])
                changed = True
            else:
                fixed.append(word)
        return " ".join(fixed) if changed else None

    # ------------------------------------------------------------------ "any word" search
    def _any_word(self, terms: list[str]) -> list[str]:
        """Merge the results of each word; rarer words count more."""
        key = tuple(fold(t) for t in terms)
        if key in self._any:
            return self._any.get(key)
        lists = [self._fulltext(t, 0, self.ANY_POOL)[0] for t in terms]
        # rarer words count more (a word with few hits is more telling than a very common one)
        score: dict[str, float] = {}
        first: dict[str, int] = {}
        for paths in lists:
            weight = 1.0 + 1.0 / max(len(paths), 1) ** 0.5
            for rank, path in enumerate(paths):
                score[path] = score.get(path, 0.0) + weight / (10 + rank)
                first.setdefault(path, len(first))
        merged = sorted(score, key=lambda p: (-score[p], first[p]))
        self._any.put(key, merged)
        return merged

    # ------------------------------------------------------------------ main entry point
    def search(self, query: str, page: int = 1, per_page: int | None = None, match: str = "all") -> dict[str, Any]:
        """Run one search page.

        Args:
            query: What the user typed.
            page: 1-based page number.
            per_page: Results per page (default 10).
            match: ``"all"``, ``"phrase"`` or ``"any"``.

        Returns:
            The JSON-ready result for ``index.html``.
        """
        start = time.perf_counter()
        per = per_page or self.PER_PAGE
        page = max(1, int(page))
        query = " ".join(query.split())
        match = match if match in MATCH_MODES else "all"
        terms = self._terms(query)
        out: dict[str, Any] = {
            "query": query, "match": match, "page": page, "per_page": per, "pages": 1, "total": 0,
            "used": query, "notes": [], "did_you_mean": None,
            "results": [], "alternatives": [], "related": [], "relaxed": False}
        if not query:
            out.update(steps=[], total_time=0.0)
            return out

        steps = []
        stage = time.perf_counter()
        fulltext = self._fulltext_page(query, terms, match, (page - 1) * per, per)
        out.update(total=fulltext.total, used=fulltext.used, relaxed=fulltext.relaxed, notes=fulltext.notes,
                   match=fulltext.match,
                   pages=max(1, min(-(-fulltext.total // per), MAX_PAGES)) if fulltext.total else 1)
        steps.append(TimingStep("Full-text search", time.perf_counter() - stage, f"{fulltext.total} matches"))

        stage = time.perf_counter()
        title_entries, suggestions = self._title_matches(query, terms)
        title_paths = {e.path for e in title_entries}
        out["related"] = [e.title for e in suggestions if e.path not in title_paths][:MAX_RELATED] if page == 1 else []
        steps.append(TimingStep("Title matches", time.perf_counter() - stage, f"{len(title_entries)} ranked first"))

        stage = time.perf_counter()
        out["results"] = self._results(query, terms, page, fulltext.paths, title_entries)
        steps.append(TimingStep("Build snippets", time.perf_counter() - stage, f"{len(out['results'])} articles"))

        stage = time.perf_counter()
        if fulltext.total <= 3 or fulltext.relaxed or not title_entries:
            out["did_you_mean"] = self._correct(terms)
        out["alternatives"] = self._alternatives(query, terms, match)
        if page == 1 and len(terms) > 1 and len(out["related"]) < MAX_RELATED:
            self._add_related_per_word(terms, title_entries, out["related"])
        steps.append(TimingStep("Alternatives", time.perf_counter() - stage))

        out["steps"] = [list(s) for s in steps]
        out["total_time"] = time.perf_counter() - start
        return out

    def _fulltext_page(self, query: str, terms: list[str], match: str, offset: int, per: int) -> _FulltextPage:
        """Full-text search, relaxing step by step when nothing matches."""
        result = _FulltextPage([], 0, match, query)
        any_list = None
        if match == "any":
            any_list = self._any_word(terms) if terms else []
            result.total = len(any_list)
        else:
            text = query if '"' in query or match == "all" else f'"{query}"'
            result.paths, result.total = self._fulltext(text, offset, per)
            if not result.total and match == "all":
                keyword_query = " ".join(terms)
                if keyword_query and fold(keyword_query) != fold(query):
                    result.paths, result.total = self._fulltext(keyword_query, offset, per)
                    if result.total:
                        result.used = keyword_query
                        result.notes.append(f"No article contains every word of “{query}”, "
                                            f"so the search used only the key words: {keyword_query}")
                if not result.total and len(terms) > 1:
                    any_list = self._any_word(terms)
                    result.total = len(any_list)
                    if result.total:
                        result.relaxed = True
                        result.match = "any"
                        result.notes.append("No article contains all the words. These articles match "
                                            "some of them (best matches first).")
            elif not result.total and match == "phrase" and len(terms) > 1:
                result.paths, result.total = self._fulltext(" ".join(terms), offset, per)
                if result.total:
                    result.notes.append("The exact phrase was not found. Showing articles that contain all the words.")
        if any_list is not None:
            result.paths = any_list[offset:offset + per]
        return result

    def _title_matches(self, query: str, terms: list[str]) -> tuple[list[Entry], list[Entry]]:
        """Articles whose title contains every query word (ranked first), and all title suggestions."""
        suggestions_paths = self._suggest(query.replace('"', ""), 14)
        if len(suggestions_paths) < 4 and terms and fold(" ".join(terms)) != fold(query):
            suggestions_paths += self._suggest(" ".join(terms), 14)
        suggestions, seen = [], set()
        for path in suggestions_paths:
            entry = self._entry(path)
            if entry is None or entry.path in seen:
                continue
            seen.add(entry.path)
            suggestions.append(entry)
        term_stems = [stem(fold(w)) for w in terms]

        def title_matches(title: str) -> bool:
            """Every query word appears (as a word start) in the title."""
            title_words = words_of(re.sub(r"\s*\(.*?\)\s*$", "", title))
            return bool(term_stems) and all(
                any(stem(w) == s or w.startswith(s) for w in title_words) for s in term_stems)

        return [e for e in suggestions if title_matches(e.title)][:MAX_TITLE_MATCHES], suggestions

    def _results(self, query: str, terms: list[str], page: int, paths: list[str],
                 title_entries: list[Entry]) -> list[dict[str, Any]]:
        """One ranked list: title matches first (page 1), then full-text matches, with snippets."""
        highlight = list({fold(w) for w in terms} | set(terms))
        phrase = fold(query.replace('"', "")) if len(terms) > 1 else None
        title_paths = {e.path for e in title_entries}
        seen = set(title_paths)
        ordered = []
        if page == 1:                                        # title matches come first, shortest title first
            ordered += [e.path for e in sorted(title_entries, key=lambda e: len(e.title))]
        ordered += [p for p in paths if p not in title_paths]
        results = []
        for path in ordered:
            entry = self._entry(path)
            if entry is None or (entry.path in seen and entry.path not in title_paths):
                continue
            seen.add(entry.path)
            doc = self._doc(entry)
            if doc is None:
                continue
            results.append({"title": entry.title, "path": entry.path, "words": doc.words,
                            "snippet": self.snippet(doc.paragraphs, highlight, phrase)})
        return results

    @staticmethod
    def _alternatives(query: str, terms: list[str], match: str) -> list[dict[str, str]]:
        """Other match modes and one-word searches to try."""
        plain = query.replace('"', "")
        alternatives = []
        if len(terms) > 1:
            if match != "phrase":
                alternatives.append({"label": "Exact phrase", "q": plain, "match": "phrase"})
            if match != "any":
                alternatives.append({"label": "Any word", "q": plain, "match": "any"})
        if match != "all":
            alternatives.append({"label": "All words", "q": plain, "match": "all"})
        if len(terms) > 1:
            for word in terms[:5]:
                alternatives.append({"label": word, "q": word, "match": "all"})
        return alternatives

    def _add_related_per_word(self, terms: list[str], title_entries: list[Entry], related: list[str]) -> None:
        """Extend ``related`` with title suggestions for each of the first three words."""
        known = {fold(x) for x in related} | {fold(e.title) for e in title_entries}
        seen_paths: set[str] = set()
        for word in terms[:3]:
            for path in self._suggest(word, 4):
                if path in seen_paths:
                    continue
                seen_paths.add(path)
                entry = self._entry(path)
                if entry and fold(entry.title) not in known and len(related) < MAX_RELATED:
                    known.add(fold(entry.title))
                    related.append(entry.title)
                if len(related) >= MAX_RELATED:
                    return
