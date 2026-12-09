#include <iostream>
#include <bits/stdc++.h>
#include <fstream>
#include <cmath>


using namespace std;

void print_grid(vector<vector<int>>& grid) {
    usleep(1000);
    cout << "\033c";
    for (vector<int>& x:grid) {
        for (int y:x) {
            cout << y << string(5-to_string(y).size(), ' ');
        }
        cout << "\n";
    }
    cout << "\n\n";
}


void complete_grid(int row, int col, vector<vector<int>>& grid, unordered_map<int,unordered_set<int>>& neighborhood) {
    unordered_set<int> cells_filled;
    int row_to_fill=-1, col_to_fill=-1;

    vector<vector<int>> deltas = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    for (vector<int> d:deltas) {
        if (0 <= row+d[0] && row+d[0] < grid.size() &&
            0 <= col+d[1] && col+d[1] < grid[0].size()) {

            if (grid[row+d[0]][col+d[1]] != -1) {
                cells_filled.insert(grid[row+d[0]][col+d[1]]);
            } else {
                if (row_to_fill != -1) return; // more than one to fill so it can't be determined
                row_to_fill=row+d[0];
                col_to_fill=col+d[1];
            }
        }
    }
    if (row_to_fill == -1) return; // nothing to fill

    for (int neighbor:neighborhood[grid[row][col]]) {
        if (cells_filled.contains(neighbor)) continue;
        grid[row_to_fill][col_to_fill] = neighbor;
        print_grid(grid);
    }
    
    for (vector<int>& d:deltas) {
        if (0 <= row+d[0] && row+d[0] < grid.size() &&
            0 <= col+d[1] && col+d[1] < grid[0].size()) {
            
            complete_grid(row+d[0], col+d[1], grid, neighborhood);
        }
    }
}


int main() {
    ifstream input_file("./day6_inputs.txt");
    if (!input_file) {
        cerr << "could not open the file\n";
        return 1;
    }

    unordered_map<int,unordered_set<int>> neighborhood;
    string line;
    while(getline(input_file, line)) {
        int i=line.find('-');
        int id_from=stoi(line.substr(0, i));

        string id_to;
        while (++i<line.size()) {
            if (line[i] != ',') {
                id_to.push_back(line[i]);
            } else {
                neighborhood[id_from].insert(stoi(id_to));
                neighborhood[stoi(id_to)].insert(id_from);
                id_to = "";
            }
        }
        neighborhood[id_from].insert(stoi(id_to));
        neighborhood[stoi(id_to)].insert(id_from);
    }   


    int cur_id, prev_id;
    for (auto& light:neighborhood) {
        if (light.second.size() != 2) continue;
        cur_id=light.first;
        break;
    }
    int n = sqrt(neighborhood.size());
    vector<vector<int>> grid(n, vector<int>(n, -1));

    int cur_row=0, cur_col=0;
    grid[cur_row][cur_col] = cur_id;
    grid[cur_row+1][cur_col] = *(neighborhood[cur_id]).begin(); // block, to start in the other direction
    print_grid(grid);

    vector<vector<int>> deltas = {{1, 0, 0, 1}, {0, -1, 1, 0}, {-1, 0, 0, -1}, {0, 1, -1, 0}};
    for (vector<int>& d:deltas) {
        for (int id:neighborhood[cur_id]) {
            if (id == grid[cur_row+d[0]][cur_col+d[1]]) continue;
            prev_id = cur_id;
            cur_id = id;
        }

        grid[cur_row+d[2]][cur_col+d[3]] = cur_id; // the direction
        print_grid(grid);
        cur_row+=d[2]; cur_col+=d[3];


        while (neighborhood[cur_id].size() != 2) {
            int next_id, side_id; // will never be left empty
            for (int id_neighbor:neighborhood[cur_id]) {
                if (id_neighbor == prev_id) continue;
                if (neighborhood[id_neighbor].size() != 4) next_id=id_neighbor;
                else side_id=id_neighbor;
            }

            grid[cur_row+d[0]][cur_col+d[1]] = side_id;
            grid[cur_row+d[2]][cur_col+d[3]] = next_id;
            print_grid(grid);
            cur_row+=d[2]; cur_col+=d[3];

            prev_id = cur_id;
            cur_id = next_id;
        }
    }

    // now all the sides are filled, lets fill inside now using what we now
    cur_row=1; cur_col=2;
    complete_grid(cur_row, cur_col, grid, neighborhood);

    unordered_map<int, vector<int>> coords;
    for (int row=0; row<n; row++) {
        for (int col=0; col<n; col++) {
            coords[grid[row][col]] = {row, col};
        }
    }

    int start_row=0, start_col=0, delta_row=0, delta_col=n-1, offset_row, offset_col;
    bool flag_swap_coords=false, flag_solution_found=false;
    vector<vector<int>> real_coords = {{0, 0}, {47, 30}, {29, 59}, {56, 35}}; // hard coded, given by the question
    for (int _=0; _<4; _++) {
        offset_row = real_coords[1][0] - abs(start_row - coords[1][0]), 
        offset_col = real_coords[1][1] - abs(start_col - coords[1][1]);

        if (abs(start_row - coords[2][0])+offset_row == real_coords[2][0] && 
            abs(start_col - coords[2][1])+offset_col == real_coords[2][1] && 
            abs(start_row - coords[3][0])+offset_row == real_coords[3][0] && 
            abs(start_col - coords[3][1])+offset_col == real_coords[3][1]) {
            
            flag_solution_found=true;
            break; // found the correct start point and offsets
        }

        offset_row = real_coords[1][1] - abs(start_row - coords[1][0]), 
        offset_col = real_coords[1][0] - abs(start_col - coords[1][1]);

        if (abs(start_row - coords[2][0])+offset_row == real_coords[2][1] && 
            abs(start_col - coords[2][1])+offset_col == real_coords[2][0] && 
            abs(start_row - coords[3][0])+offset_row == real_coords[3][1] && 
            abs(start_col - coords[3][1])+offset_col == real_coords[3][0]) {

            flag_swap_coords=true;
            flag_solution_found=true;
            break; // found the correct start point and offsets
        }


        start_row+=delta_row;
        start_col+=delta_col;

        int new_delta_row = delta_col;
        int new_delta_col = -delta_row;

        delta_row=new_delta_row;
        delta_col=new_delta_col;
    }

    if (!flag_solution_found) {
        cout << "No solution found\n";
        return 0;
    }

     // hard coded, given by the question
    int target_row = coords[2026][0],
        target_col = coords[2026][1];

    int answer_row = abs(start_row - target_row) + offset_row,
        answer_col = abs(start_col - target_col) + offset_col;

    if (flag_swap_coords) {
        cout << "answer : " << answer_col << "," << answer_row << "\n";
    } else {
        cout << "answer : " << answer_row << "," << answer_col << "\n";
    }

    return 0;

}