#include <iostream>
#include <bits/stdc++.h>
#include <fstream>


using namespace std;

int main() {
    ifstream input_file("./day2_inputs.txt");
    if (!input_file) {
        cerr << "could not open the file\n";
        return 1;
    }

    string line;
    getline(input_file, line);
    
    unordered_map<char, int> c_to_i = {{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};

    long long answer=0;
    char cur_c = 'r';
    for (char next_c:line) {
        if (c_to_i[next_c] - c_to_i[cur_c] > 0) {
            answer += c_to_i[next_c] - c_to_i[cur_c];
        } else {
            answer += 5 - c_to_i[cur_c] + 1 + c_to_i[next_c];
        }
        cur_c = next_c;
    }

    cout << "answer : " << answer << "\n";

    return 0;

}