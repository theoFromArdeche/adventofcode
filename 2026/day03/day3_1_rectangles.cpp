#include <iostream>
#include <bits/stdc++.h>
#include <fstream>


using namespace std;

void update_occ(vector<vector<int>>& occ, string& line) {
    for (int i=0; i<line.size(); i++) {
        if (line[i] != '#') continue;

        for (int j=i+1; j<line.size(); j++) {
            if (line[j] != '#') continue;

            occ[i][j]++;
        }
    }
}

int main() {
    ifstream input_file("./day3_inputs.txt");
    if (!input_file) {
        cerr << "could not open the file\n";
        return 1;
    }

    string line;
    getline(input_file, line);
    vector<vector<int>> occ(line.size(), vector<int>(line.size(), 0));
    update_occ(occ, line);

    while (getline(input_file, line)) {
        update_occ(occ, line);
    }

    int answer=0;
    for (vector<int>& v:occ) {
        for (int x:v) {
            if (x<=1) continue;
            answer += x*(x-1)/2;
        }
    }
    
    cout << "answer : " << answer << "\n";

    return 0;

}

