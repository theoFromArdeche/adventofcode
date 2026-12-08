#include <iostream>
#include <bits/stdc++.h>
#include <fstream>


using namespace std;

bool is_valid(string& line, int l) {
    for (int i=0; i<l; i++) {
        char special_c = ' ';
        for (int j=1; i+j*l<line.size(); j++) {
            if (line[i+j*l] == '?') continue;
            if (special_c == ' ' && line[i] == '?') special_c = line[i+j*l];

            if (line[i] != line[i+j*l] && special_c != line[i+j*l]) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    ifstream input_file("./day4_inputs.txt");
    if (!input_file) {
        cerr << "could not open the file\n";
        return 1;
    }
    string barcode;
    string line;
    int answer=0;
    while(getline(input_file, line)) {
        barcode += line;
    }

    for (int l=1; l<=barcode.size(); l++) {
        if (is_valid(barcode, l)) {
            answer+=l;
            break;
        }
    }

    cout << "answer : " << answer << "\n";

    return 0;

}

