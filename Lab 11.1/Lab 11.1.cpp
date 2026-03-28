// Lab 11.1.cpp : This file contains the 'main' function. Program execution begins and ends there.
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <ctime>

using namespace std;

// 1. Function to create a data file with real numbers
void createDataFile(const string& fileName) {
    ofstream fout(fileName, ios::binary);
    if (!fout) {
        cerr << "Error: Could not open file for writing!" << endl;
        return;
    }

    int count;
    cout << "Enter the number of elements to generate: ";
    cin >> count;

    for (int i = 0; i < count; ++i) {
        // Generates random doubles between -10.0 and 10.0
        double value = (rand() % 200 - 100) / 10.0;
        fout.write(reinterpret_cast<char*>(&value), sizeof(value));
    }
    fout.close();
}

// 2. Function to filter values that can be results of exp(x) (i.e., value > 0)
void filterExponentialValues(const string& inputName, const string& outputName) {
    ifstream fin(inputName, ios::binary);
    ofstream fout(outputName, ios::binary);

    if (!fin || !fout) {
        cerr << "Error: File operation failed during filtering!" << endl;
        return;
    }

    double value;
    while (fin.read(reinterpret_cast<char*>(&value), sizeof(value))) {
        // The range of exp(x) is (0, +infinity)
        if (value > 0) {
            fout.write(reinterpret_cast<char*>(&value), sizeof(value));
        }
    }

    fin.close();
    fout.close();
}

// 3. Function to display file content on the screen
void displayFileContent(const string& fileName) {
    ifstream fin(fileName, ios::binary);
    if (!fin) {
        cerr << "Error: Could not open file for reading!" << endl;
        return;
    }

    double value;
    cout << "Content of '" << fileName << "':" << endl;
    while (fin.read(reinterpret_cast<char*>(&value), sizeof(value))) {
        cout << fixed << setprecision(2) << value << " ";
    }
    cout << endl << "------------------------------------" << endl;

    fin.close();
}

int main() {
    srand(static_cast<unsigned>(time(0))); // Seed for randomness

    string fName1, fName2;

    cout << "Enter the name for the input file: ";
    cin >> fName1;
    cout << "Enter the name for the result file: ";
    cin >> fName2;

    cout << "\n--- Creating Initial Data ---" << endl;
    createDataFile(fName1);

    cout << "\nInitial Data:" << endl;
    displayFileContent(fName1);

    cout << "\nFiltering values (where value > 0)..." << endl;
    filterExponentialValues(fName1, fName2);

    cout << "\nResult (Values that could be exp(x)):" << endl;
    displayFileContent(fName2);

    return 0;
}