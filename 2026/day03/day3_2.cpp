#include <iostream>
#include <bits/stdc++.h>
#include <fstream>


using namespace std;

bool is_point_valid(vector<string>& puzzle, pair<int,int> p) {
    return p.first >= 0 && p.first < puzzle.size() &&
            p.second >= 0 && p.second < puzzle[0].size() && 
            puzzle[p.first][p.second] == '#';
}

int main() {
    ifstream input_file("./day3_inputs.txt");
    if (!input_file) {
        cerr << "could not open the file\n";
        return 1;
    }

    string line;
    vector<string> puzzle;
    while (getline(input_file, line)) {
        puzzle.push_back(line);
    }
    
    vector<pair<int,int>> points;
    int answer=0;
    for (int i=0; i<puzzle.size(); i++) {
        for (int j=0; j<puzzle[0].size(); j++) {
            if (puzzle[i][j] != '#') continue;
            pair<int,int> p_1 = make_pair(i,j);

            for (pair<int,int> p_2:points) {
                
                int a = p_2.first-p_1.first, b = p_2.second-p_1.second; // p_1 -> p_2
                int a_2 = b, b_2 = -a; // p_2 -> p_3
                pair<int,int> p_3 = make_pair(p_2.first + a_2, p_2.second + b_2);

                int a_3 = b_2, b_3 = -a_2; // p_3 -> p_4
                pair<int,int> p_4 = make_pair(p_3.first + a_3, p_3.second + b_3);

                if (p_2.first > p_3.first &&
                    p_1.first > p_4.first &&
                    is_point_valid(puzzle, p_3) &&
                    is_point_valid(puzzle, p_4)) {
                    
                    answer++;
                }
            }
            points.push_back(p_1);
        }
    }

    cout << "answer : " << answer << "\n";

    return 0;
}
