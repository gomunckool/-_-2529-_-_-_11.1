#include <iostream>
#include <fstream>
#include <string>

using namespace std;

void createSourceFile(string fileName) {
    ofstream outFile(fileName, ios::out | ios::binary);
    if (!outFile) {
        cerr << "Error creating file!" << endl;
        return;
    }

    cout << "Enter characters to write to file: " << endl;
    string input;
    getline(cin, input);

    if (!input.empty()) {
        outFile.write(input.c_str(), input.length());
    }

    outFile.close();
}

bool isLatin(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

void filterToNewFile(string srcName, string destName) {
    ifstream srcFile(srcName, ios::in | ios::binary);
    ofstream destFile(destName, ios::out | ios::binary);

    if (!srcFile || !destFile) {
        cerr << "Error opening files for processing!" << endl;
        return;
    }

    char ch;
    while (srcFile.read(&ch, sizeof(char))) {
        if (isLatin(ch)) {
            destFile.write(&ch, sizeof(char));
        }
    }

    srcFile.close();
    destFile.close();
}

void printFileContent(string fileName) {
    ifstream inFile(fileName, ios::in | ios::binary);
    if (!inFile) {
        cerr << "File " << fileName << " not found." << endl;
        return;
    }

    char ch;
    cout << "Result file content: ";
    while (inFile.read(&ch, sizeof(char))) {
        cout << ch;
    }
    cout << endl;

    inFile.close();
}

int main() {
    string firstFile, secondFile;

    cout << "Enter source file name: ";
    cin >> firstFile;
    cout << "Enter result file name: ";
    cin >> secondFile;

    cin.ignore(); 

    createSourceFile(firstFile);
    filterToNewFile(firstFile, secondFile);
    printFileContent(secondFile);

    return 0;
}
