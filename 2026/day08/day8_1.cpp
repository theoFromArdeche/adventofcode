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
    int password_start = stoi(line.substr(strlen("Password start: "), line.size()-strlen("Password start: ")));

    getline(input_file, line);
    int password_length = stoi(line.substr(strlen("Password length: "), line.size()-strlen("Password length: ")));


    int N=1;
    while (seed.size()<password_start+password_length) {
        string letters_to_add = seed.substr(N-1, N);
        reverse(letters_to_add.begin(), letters_to_add.end());
        seed += letters_to_add;
        N++;
    }

    cout << seed << "\n";
    cout << "answer : " << seed.substr(password_start-1, password_length) << "\n";

    return 0;

}

