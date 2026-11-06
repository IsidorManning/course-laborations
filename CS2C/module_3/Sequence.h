#ifndef SEQUENCE_h
#define SEQUENCE_h

#include <cstdlib>

namespace cs_sequence {


    class Sequence {

    public:
        typedef int value_type;
        typedef size_t size_type;

        
        Sequence();	
        ~Sequence();	

        Sequence(const Sequence &s);	
        Sequence operator=(const Sequence &s);

        void start();        
        void advance();

        void insert(const value_type& entry);
        void attach(const value_type& entry);
        void remove_current();

        size_type size() const;
        bool is_item() const;
        value_type current() const;
    private:
        struct node {
            value_type data;
            node *next;
        };

        node *headPtr, *tailPtr, *cursor, *precursor;
        size_type numItems;

        void copy(const Sequence &s);
        void clear();
    };
}
#endif