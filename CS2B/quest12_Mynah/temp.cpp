/******************************************************************************

Welcome to GDB Online.
  GDB online is an online compiler and debugger tool for C, C++, Python, PHP, Ruby, 
  C#, OCaml, VB, Perl, Swift, Prolog, Javascript, Pascal, COBOL, HTML, CSS, JS
  Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <stdio.h>
#include <ctime>
#include <cstdlib>
#include <iostream>
#include <unistd.h>
#include <string>
#include <vector>


using namespace std;

vector<int> create_random_ints(int n, int &total) {
    vector<int> random_ints;
    for (size_t i = 0; i < n; i++) {
        int rand_int = rand() & 999;
        random_ints.push_back(rand_int);
        total += rand_int;
    }
    return random_ints;
}

vector<double> calculate_errors(vector<float> guesses, int answer) {
    vector<double> differences;
    for (int i = 0; i < guesses.size(); i++) {
        differences.push_back(guesses[i] - answer / 10.0);
    }
    return differences;
}

int get_winner_index(vector<double> errors) {
    int best_player_i = 0;
    float best_score = errors[0];
    for (int i = 1; i < errors.size(); i++)
        if (errors[i] < best_score){
            best_score = errors[i];
            best_player_i = i;
        }
    return best_player_i;
}

int main()
{
    // Declares the vectors for the players as well as their guesses; also sets a random seed
    vector<string> players;
    vector<float> player_guesses;
    //srand((unsigned) time(nullptr));
    
    int total = 0;

    // Creates the n random numbers and gets total
    vector<int> random_ints = create_random_ints(10, total);
    
    cout << "Take a good look at the numbers on the next line for the next 5 seconds..." << endl;
    
    for (int i = 0; i < random_ints.size(); i++){
        cout << random_ints[i] << "   ";
    }
    
    cout << '\r' << flush;
    sleep(5);
    cout << "                                                                                  " << endl;
    
    bool keep_going = true;
    float guess;
    string name; 
    
    while (keep_going) {
        cout << "What is your name: ";
        cin >> name;
        if (name == "done") break;
        cout << endl;
        cout << "Dear " << name << ", what do you think the average is: ";
        cin >> guess;
        cout << endl;
        players.push_back(name);
        player_guesses.push_back(guess);
    }
    
    
    // Determines how much each person is off by
    vector<double> differences = calculate_errors(player_guesses, total);
    
    // Checks to see who has the best guess
    
    int winnder_index = get_winner_index(differences);
        
    cout << "Congratulations " << players[winnder_index] << " you had the best guess, you were off by " << differences[winnder_index]; 
    return 0;
}


