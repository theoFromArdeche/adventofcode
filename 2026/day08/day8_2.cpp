#include <iostream>
#include <bits/stdc++.h>
#include <fstream>


using namespace std;


int main() {
    ifstream input_file("./day8_inputs.txt");
    if (!input_file) {
        cerr << "could not open the file\n";
        return 1;
    }

    string line;
    getline(input_file, line);
    string seed = line.substr(strlen("Seed: "), line.size()-strlen("Seed: "));

    getline(input_file, line);
    long long password_start = stoi(line.substr(strlen("Password start: "), line.size()-strlen("Password start: ")));
    password_start += 100000000000000;

    getline(input_file, line);
    long long password_length = stoi(line.substr(strlen("Password length: "), line.size()-strlen("Password length: ")));

    int N=1;
    long long seed_size=seed.size();
    vector<long long> index_N_start = {0};
    while (seed_size<password_start+password_length) {
        seed_size+=N++;
        index_N_start.push_back(seed_size);
    }

    string password(password_length, ' ');
    for (int letter=0; letter<password_length; letter++) {
        long long index_letter=password_start-1+letter; // password_start is 1-based
        while (index_letter>=seed.size()) {
            int max_N = 1;
            for (int n=0; n<index_N_start.size(); n++) {
                if (index_letter<index_N_start[n]) {
                    max_N = n;
                    break;
                }
            }
            long long index_in_N=index_N_start[max_N]-1-index_letter;

            index_letter = max_N-1 + index_in_N;
        }
        password[letter] = seed[index_letter];
    }
    
    cout << "answer : " << password << "\n";

    return 0;

}

