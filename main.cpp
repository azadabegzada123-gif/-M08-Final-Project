#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <windows.h>

using namespace std;

void FindMaxDimensions(string fileName, int& maxX, int& maxY) {
    ifstream inFS;
    string line;
    int xVal;
    int yVal;
    string blockChar;

    maxX = 0;
    maxY = 0;

    inFS.open(fileName);
    if (!inFS.is_open()) {
        cout << "Could not open file " << fileName << endl;
        return;
    }

    while (getline(inFS, line)) {
        stringstream inSS(line);
        if (inSS >> xVal >> blockChar >> yVal) {
            if (xVal > maxX) {
                maxX = xVal;
            }
            if (yVal > maxY) {
                maxY = yVal;
            }
        }
    }

    inFS.close();
}

void PopulateGrid(string fileName, vector<vector<string>>& grid) {
    ifstream inFS;
    string line;
    int xVal;
    int yVal;
    string blockChar;

    inFS.open(fileName);
    if (!inFS.is_open()) {
        cout << "Could not open file " << fileName << endl;
        return;
    }

    while (getline(inFS, line)) {
        stringstream inSS(line);
        if (inSS >> xVal >> blockChar >> yVal) {
            grid.at(yVal).at(xVal) = blockChar;
        }
    }

    inFS.close();
}

void PrintGrid(const vector<vector<string>>& grid, int maxX, int maxY) {
    int row;
    int col;

    for (row = maxY; row >= 0; --row) {
        for (col = 0; col <= maxX; ++col) {
            cout << grid.at(row).at(col);
        }
        cout << endl;
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);

    string fileName = "input.txt";
    int maxX = 0;
    int maxY = 0;

    FindMaxDimensions(fileName, maxX, maxY);

    vector<vector<string>> grid(maxY + 1, vector<string>(maxX + 1, " "));

    PopulateGrid(fileName, grid);

    PrintGrid(grid, maxX, maxY);

    return 0;
}
