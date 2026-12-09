#include <iostream>
#include <bits/stdc++.h>
#include <fstream>


using namespace std;

void f1(string& cmd, string& A, unordered_map<string, pair<int,int>>& locations) {
    // A is at ...
    int start_x=cmd.find(" is at ")+strlen(" is at "),
        start_y=cmd.find(',')+1;

    int x = stoi(cmd.substr(start_x, start_y-1-start_x)),
        y = stoi(cmd.substr(start_y, cmd.size()-start_y));

    locations[A] = make_pair(x, y);
}

void f2(pair<int,int>& deltas, string& A, string& B, unordered_map<string, pair<int,int>>& locations) {
    locations[A] = make_pair(locations[B].first+deltas.first, locations[B].second+deltas.second);
}

void f3_1(string& A, string& B, string& C, unordered_map<string, pair<int,int>>& locations) {
    // we know B and C
    int x = locations[B].first  + (locations[C].first  - locations[B].first)  / 2,
        y = locations[B].second + (locations[C].second - locations[B].second) / 2;

    locations[A] = make_pair(x, y);
}

void f3_2(string& A, string& B, string& C, unordered_map<string, pair<int,int>>& locations) {
    // we know A and C
    // 2a - c = b 
    int x = 2*locations[A].first  + locations[C].first,
        y = 2*locations[A].second + locations[C].second;

    locations[B] = make_pair(x, y);
}

void f3_3(string& A, string& B, string& C, unordered_map<string, pair<int,int>>& locations) {
    // we know A and B

    // 2a - b = c
    int x = 2*locations[A].first  - locations[B].first,
        y = 2*locations[A].second - locations[B].second;

    locations[C] = make_pair(x, y);
}


void explore(string& A,
             unordered_map<string, vector<pair<pair<int,int>, vector<string>>>>& neighborhood,
             unordered_map<string, pair<int,int>>& locations,
             unordered_map<string, int>& visiting_id,
             int cur_visit_id) {

    // A is known or is from its neighborhood
    if (visiting_id[A] >= cur_visit_id) return;
    locations[A]=make_pair(INT_MAX,INT_MAX);
    visiting_id[A] = cur_visit_id;

    for (auto& neighbors:neighborhood[A]) {
        if (neighbors.second.size() == 1) { // from
            string& B = neighbors.second[0];
            explore(B, neighborhood, locations, visiting_id, cur_visit_id);

            if (locations[B].first != INT_MAX) {
                f2(neighbors.first, A, B, locations);
                visiting_id[A] = INT_MAX;
                return;
            }

        } else { // between
            string& AA=neighbors.second[0],
                    BB=neighbors.second[1],
                    CC=neighbors.second[2];

            string expl1, expl2;
            if      (neighbors.first.first == 1) {expl1=BB; expl2=CC;}
            else if (neighbors.first.first == 2) {expl1=AA; expl2=CC;}
            else if (neighbors.first.first == 3) {expl1=AA; expl2=BB;}

            explore(expl1, neighborhood, locations, visiting_id, cur_visit_id);
            explore(expl2, neighborhood, locations, visiting_id, cur_visit_id);

            if (locations[expl1].first != INT_MAX && locations[expl2].first != INT_MAX) {
                
                if      (neighbors.first.first == 1) f3_1(AA, BB, CC, locations);
                else if (neighbors.first.first == 2) f3_2(AA, BB, CC, locations);
                else if (neighbors.first.first == 3) f3_3(AA, BB, CC, locations);

                visiting_id[A] = INT_MAX;
                return;
            }
        }
    }
}


int main() {
    ifstream input_file("./day7_inputs.txt");
    if (!input_file) {
        cerr << "could not open the file\n";
        return 1;
    }

    string line;
    unordered_map<string, pair<int,int>> locations;
    unordered_map<string, vector<pair<pair<int,int>, vector<string>>>> neighborhood;
    unordered_map<string, int> visiting_id;

    while(getline(input_file, line)) {
        if (line.contains(" is at ")) {
            string A = line.substr(0, line.find(" is at "));
            f1(line, A, locations);
            visiting_id[A]=INT_MAX;
            continue;
        }

        if (line.contains(" is between ")) {
            // A is between B and C
            int index_start_B = line.find(" is between ")+strlen(" is between "),
                index_end_B = line.find(" and "),
                index_start_C = index_end_B + strlen(" and ");
            string A = line.substr(0, line.find(" is between ")),
                   B = line.substr(index_start_B, index_end_B - index_start_B),
                   C = line.substr(index_start_C, line.size() - index_start_C);
            
            // the hard coded values serves as id to know which between function to call 
            vector<string> keys = {A, B, C};
            neighborhood[A].push_back(make_pair(make_pair(1,0), keys));
            neighborhood[B].push_back(make_pair(make_pair(2,0), keys));
            neighborhood[C].push_back(make_pair(make_pair(3,0), keys));

        } else {
            // A is ... from B
            int index_start_B = line.find(" from ")+strlen(" from ");
            string A = line.substr(0, line.find(" is ")),
                   B = line.substr(index_start_B, line.size()-index_start_B);

            int start_delta_x = line.find(" is ")+strlen(" is "),
                end_delta_y = line.find(" from ");

            int delta_x = stoi(line.substr(start_delta_x, line.find(",")-start_delta_x)),
                delta_y = stoi(line.substr(line.find(",")+1, end_delta_y-line.find(",")-1));

            vector<string> keys = {B};
            neighborhood[A].push_back(make_pair(make_pair(delta_x,delta_y), keys));

            keys = {A};
            neighborhood[B].push_back(make_pair(make_pair(-delta_x,-delta_y), keys));
        }
    }

    int cur_visit_id = 1;
    for (auto& n:neighborhood) {
        string A = n.first;
        explore(A, neighborhood, locations, visiting_id, cur_visit_id++);
    }

    cout << "answer: " << locations["SHOVEL"].first << "," << locations["SHOVEL"].second << "\n";

    return 0;

}

