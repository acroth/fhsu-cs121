/*
Author: Alexander Roth
Date: 11-04-2026
Purpose: Practice reading and writing to a one-dimensional array
*/

#include <iostream>
#include <fstream>
#include <string>
#include <cassert>
using namespace std;

const int MAX_FILENAME_LENGTH = 256;

// Function prototypes
void displayWelcome();
void getFileNames(char inputFileName[], char outputFileName[]);
bool openFiles(ifstream& inputFile, ofstream& outputFile, const char inputFileName[], const char outputFileName[]);
int countWords(ifstream& inputFile);
void reportResult(ofstream& outputFile, const char inputFileName[], int wordCount);
void closeFiles(ifstream& inputFile, ofstream& outputFile);

int main()
{
    char inputFileName[MAX_FILENAME_LENGTH];
    char outputFileName[MAX_FILENAME_LENGTH];

    ifstream inputFile;
    ofstream outputFile;

    displayWelcome();
    getFileNames(inputFileName, outputFileName);

    // Stop if either file could not be opened
    if (!openFiles(inputFile, outputFile, inputFileName, outputFileName))
    {
        return 1;
    }

    int wordCount = countWords(inputFile);
    reportResult(outputFile, inputFileName, wordCount);
    closeFiles(inputFile, outputFile);

    return 0;
}
void displayWelcome()
{
    cout << "Welcome to file stream counting program." << endl;
    cout << "To use this program you must have an input file that has text "
         << "to count how many words are there!" << endl << endl;
}

void getFileNames(char inputFileName[], char outputFileName[])
{
    // the arrays must exist
    assert(inputFileName != NULL);
    assert(outputFileName != NULL);

    cout << "Please enter the input file full name including the file extension: ";
    cin.getline(inputFileName, MAX_FILENAME_LENGTH);

    cout << "Please enter the output file full name including the file extension: ";
    cin.getline(outputFileName, MAX_FILENAME_LENGTH);
    cout << endl;
}

bool openFiles(ifstream& inputFile, ofstream& outputFile,
               const char inputFileName[], const char outputFileName[])
{
    // Streams start closed and the names exist
    assert(!inputFile.is_open());
    assert(!outputFile.is_open());
    assert(inputFileName != NULL);
    assert(outputFileName != NULL);

    inputFile.open(inputFileName);
    if (!inputFile)
    {
        cout << "Error: could not open input file \"" << inputFileName << "\"." << endl;
        return false;
    }

    outputFile.open(outputFileName);
    if (!outputFile)
    {
        cout << "Error: could not open output file \"" << outputFileName << "\"." << endl;
        inputFile.close();
        return false;
    }

    // Both streams are open and ready
    assert(inputFile.is_open() && outputFile.is_open());
    return true;
}

int countWords(ifstream& inputFile)
{
    // Input stream must be open
    assert(inputFile.is_open());
    // holds each word as it is read
    string currentWord;
    // running total of words
    int wordCount = 0;

    while (inputFile >> currentWord)
    {
        wordCount++;
    }

    // The whole file was read and the count is valid
    assert(inputFile.eof());
    assert(wordCount >= 0);
    return wordCount;
}

void reportResult(ofstream& outputFile, const char inputFileName[], int wordCount)
{
    // Output stream open and count valid
    assert(outputFile.is_open());
    assert(inputFileName != NULL);
    assert(wordCount >= 0);

    cout << "The input file contains " << wordCount << " words." << endl;

    outputFile << "The input file \"" << inputFileName << "\" contains "
               << wordCount << " words." << endl;

    // The write to the output file succeeded
    assert(outputFile.good());
}

void closeFiles(ifstream& inputFile, ofstream& outputFile)
{
    // Both streams open
    assert(inputFile.is_open());
    assert(outputFile.is_open());

    inputFile.close();
    outputFile.close();

    // Both streams closed
    assert(!inputFile.is_open());
    assert(!outputFile.is_open());
}