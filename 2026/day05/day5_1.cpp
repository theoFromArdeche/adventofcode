#include <iostream>
#include <bits/stdc++.h>
#include <fstream>


using namespace std;

void f1(string& cmd, string& screen) {
    if (screen == "0") screen = cmd[1];
    else screen.push_back(cmd[1]);
}

void f2(string& cmd, string& screen) {
    int val=stoi(screen), mul=cmd[2]-'0';
    screen = to_string(val*mul);
}

void f3(string& cmd, string& screen) {
    int val=stoi(screen), div=cmd[2]-'0';
    screen = to_string(val/div);
}

void f4(string& cmd, string& screen) {
    for (char& c:screen) {
        if (c == cmd[1]) c=cmd[4];
    }
}

void f5(string& screen) {
    if (screen == "0") return;
    int num=stoi(screen);
    string new_screen;
    while (num) {
        new_screen.push_back('0'+(num%8));
        num/=8;
    }
    reverse(new_screen.begin(), new_screen.end());
    screen = new_screen;
}

void f6(string& screen) {
    if (screen.size() == 1) screen[0] = '0';
    else screen.pop_back();
}


void evaluate(string& cmd, string& screen) {
    if (cmd[1] == '/') return f3(cmd, screen);
    if (cmd[1] == '*') return f2(cmd, screen);
    if (cmd[2] == '-') return f4(cmd, screen);
    if (cmd[1] == 'o') return f5(screen);
    if (cmd[1] == 'b') return f6(screen);
    return f1(cmd, screen);
}


int main() {
    ifstream input_file("./day5_inputs.txt");
    if (!input_file) {
        cerr << "could not open the file\n";
        return 1;
    }

    string line;
    getline(input_file, line);
    int i=0;
    vector<string> commands;
    while (i<line.size()) {
        string cmd = "";
        while (line[i] != ']') {
            cmd.push_back(line[i++]);
        }
        cmd.push_back(']');
        commands.push_back(cmd);
        i+=2;
    }

    string screen, screenshot1, screenshot2;
    unordered_set<int> reachable_number;
    for (string& cmd1:commands) {
        screen = "0"; 
        evaluate(cmd1, screen);
        reachable_number.insert(stoi(screen));
        screenshot1 = screen;

        for (string& cmd2:commands) {
            evaluate(cmd2, screen);
            reachable_number.insert(stoi(screen));
            screenshot2 = screen;

            for (string& cmd3:commands) {
                evaluate(cmd3, screen);
                reachable_number.insert(stoi(screen));
                screen = screenshot2;
            }
            screen = screenshot1;
        }
    }

    int answer=0;
    for (int x:reachable_number) {
        answer+=x;
    }

    cout << "answer : " << answer << "\n";

    return 0;

}

