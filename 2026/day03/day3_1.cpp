#include <iostream>
#include <bits/stdc++.h>
#include <fstream>


using namespace std;

void search_squares(vector<vector<vector<bool>>>& occ, string& line, int row, int& answer) {
    for (int i=0; i<line.size(); i++) {
        if (line[i] != '#') continue;

        for (int j=i+1; j<line.size(); j++) {
            if (line[j] != '#') continue;

            if (row-(j-i) >= 0 && occ[row-(j-i)][i][j]) {
                answer++;
            }
            occ[row][i][j]=true;
        }
    }
}

int main() {
    ifstream input_file("./day3_inputs.txt");
    if (!input_file) {
        cerr << "could not open the file\n";
        return 1;
    }

    int row=0, answer=0;
    string line;
    getline(input_file, line);
    vector<vector<vector<bool>>> occ(
        1, vector<vector<bool>>(
        line.size(), vector<bool>(
        line.size(), false))
    );
    search_squares(occ, line, row++, answer);

    while (getline(input_file, line)) {
        occ.push_back(vector<vector<bool>>(
            line.size(), vector<bool>(
            line.size(), false))
        );
        search_squares(occ, line, row++, answer);
    }
    
    cout << "answer : " << answer << "\n";

    return 0;

}