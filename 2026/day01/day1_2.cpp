#include <iostream>
#include <bits/stdc++.h>
#include <fstream>


using namespace std;

int main() {
    ifstream input_file("./day1_inputs.txt");

    string line;
    vector<pair<int,int>> occ(1000, make_pair(0, 0));
    for (int i=0; i<occ.size(); i++) {
        occ[i] = make_pair(1000, i);
    }

    while(getline(input_file, line)) {
        int x=stoi(line);
        if (occ[x].first == 1000) occ[x].first = 0;
        occ[x].first++;
    }
    sort(occ.begin(), occ.end());

    int answer = occ[0].second * occ[1].second * occ[2].second;
    cout << "answer : " << answer << "\n";

    input_file.close();

    return 0;

}