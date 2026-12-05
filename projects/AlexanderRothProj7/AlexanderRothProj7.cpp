/*
Author: Alexander Roth
Date: 11-08-2026
Purpose: Create a Caesar Cipher program to encrypt and decrypt text files
*/

#include <iostream>
#include <fstream>
#include <string>
#include <cassert>
using namespace std;

const int FIRST_PRINTABLE = 32;
const int LAST_PRINTABLE = 126;
const int PRINTABLE_RANGE = LAST_PRINTABLE - FIRST_PRINTABLE + 1;// 95 characters

char shiftCharacter(char ch, int shift);
bool openFiles(ifstream& inputFile, ofstream& outputFile,
               const string& inputFileName, const string& outputFileName);

// Preconditions:  none.
// Postconditions: inputFileName and outputFileName hold the file names the
//                 user typed (non-empty); shift holds the integer the user
//                 entered (any value, including negative).
void getUserInput(string& inputFileName, string& outputFileName, int& shift)
{
    // Clear the newline left behind by the menu choice before using getline
    cin.ignore(10000, '\n');
    cout << "Enter the input file name including the extension: ";
    getline(cin, inputFileName);
    while (inputFileName.empty())
    {
        cout << "File name cannot be empty. Enter the input file name: ";
        getline(cin, inputFileName);
    }

    cout << "Enter the output file name including the extension: ";
    getline(cin, outputFileName);
    while (outputFileName.empty())
    {
        cout << "File name cannot be empty. Enter the output file name: ";
        getline(cin, outputFileName);
    }

    // Keep asking until the user enters a valid integer
    cout << "Enter the shift value (any integer): ";
    while (!(cin >> shift))
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid number. Enter the shift value: ";
    }

    // Postconditions: both names were filled in
    assert(!inputFileName.empty());
    assert(!outputFileName.empty());
}

// Preconditions:  input is open and readable; output is open and writable;
//                 shift is any integer.
// Postconditions: every character of input has been written to output.
// 
void encrypt(istream& input, ostream& output, int shift)
{
    assert(input.good());
    assert(output.good());

    char currentChar;
    while (input.get(currentChar))
    {
        char encrypted = shiftCharacter(currentChar, shift);

        // Shifting back by the same amount must restore the original
        assert(shiftCharacter(encrypted, -shift) == currentChar);

        output.put(encrypted);
    }

    assert(input.eof());
    assert(output.good());
}

// Preconditions:  input is open and readable and holds text encrypted with
//                 the same shift; output is open and writable.
// Postconditions: every character of input has been written to output
void decrypt(istream& input, ostream& output, int shift)
{
    assert(input.good());
    assert(output.good());

    char currentChar;
    while (input.get(currentChar))
    {
        // Decrypting is encrypting with the opposite shift
        char decrypted = shiftCharacter(currentChar, -shift);

        // Shifting forward by the same amount must restore the input
        assert(shiftCharacter(decrypted, shift) == currentChar);

        output.put(decrypted);
    }

    assert(input.eof());
    assert(output.good());
}

int main()
{
    int choice = 0;          // menu selection entered by the user
    string inputFileName;    // name of the file to read
    string outputFileName;   // name of the file to write
    int shift = 0;           // number of positions to shift
    ifstream inputFile;      // input file stream
    ofstream outputFile;     // output file stream

    cout << "Welcome to the Caesar Cipher program." << endl;
    cout << "Encrypt a text file with a shift value, then decrypt it" << endl;
    cout << "using the same shift value to get the original text back." << endl;

    do
    {
        cout << "\nMenu:\n";
        cout << "1. Encrypt a file\n";
        cout << "2. Decrypt a file\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        // A non-numeric entry puts cin in a failed state; recover from it
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            choice = 0;   // forces the default (invalid) case below
        }

        switch (choice)
        {
        case 1:   // Encrypt
            getUserInput(inputFileName, outputFileName, shift);
            if (openFiles(inputFile, outputFile, inputFileName, outputFileName))
            {
                encrypt(inputFile, outputFile, shift);

                // Close streams
                inputFile.close();
                outputFile.close();
                cout << "Encrypted text written to " << outputFileName << "." << endl;
            }
            break;

        case 2:   // Decrypt
            getUserInput(inputFileName, outputFileName, shift);
            if (openFiles(inputFile, outputFile, inputFileName, outputFileName))
            {
                decrypt(inputFile, outputFile, shift);

                // Close streams
                inputFile.close();
                outputFile.close();
                cout << "Decrypted text written to " << outputFileName << "." << endl;
            }
            break;

        case 3:   // Exit
            cout << "Goodbye!" << endl;
            break;

        default:
            cout << "Invalid choice. Please try again." << endl;
        }

        // Every pass through the menu leaves both streams closed
        assert(!inputFile.is_open());
        assert(!outputFile.is_open());

    } while (choice != 3);

    return 0;
}

// Preconditions:  ch is any character; shift is any integer.
// Postconditions: if ch is printable, returns ch moved by shift positions
char shiftCharacter(char ch, int shift)
{
    int code = static_cast<unsigned char>(ch);
    if (code < FIRST_PRINTABLE || code > LAST_PRINTABLE)
    {
        return ch;
    }

    // Reduce the shift to 0..94; C++ % can return negatives, so fix those
    int normalizedShift = shift % PRINTABLE_RANGE;
    if (normalizedShift < 0)
    {
        normalizedShift += PRINTABLE_RANGE;
    }
    assert(normalizedShift >= 0 && normalizedShift < PRINTABLE_RANGE);

    int position = (code - FIRST_PRINTABLE + normalizedShift) % PRINTABLE_RANGE;
    char result = static_cast<char>(position + FIRST_PRINTABLE);

    // Postconditions: a printable character always stays printable
    assert(result >= FIRST_PRINTABLE && result <= LAST_PRINTABLE);
    return result;
}

// Preconditions:  inputFile and outputFile are not open; the file names
//                 are non-empty.
// Postconditions: returns true if inputFile is open for reading and
//                 outputFile is open for writing.
bool openFiles(ifstream& inputFile, ofstream& outputFile,
               const string& inputFileName, const string& outputFileName)
{
    // Preconditions: streams start closed and names were given
    assert(!inputFile.is_open());
    assert(!outputFile.is_open());
    assert(!inputFileName.empty());
    assert(!outputFileName.empty());

    // Reset any error flags left from a previous run through the menu
    inputFile.clear();
    outputFile.clear();

    inputFile.open(inputFileName.c_str());
    if (!inputFile)
    {
        cout << "Error: could not open input file \"" << inputFileName << "\"." << endl;
        inputFile.clear();
        return false;
    }

    outputFile.open(outputFileName.c_str());
    if (!outputFile)
    {
        cout << "Error: could not open output file \"" << outputFileName << "\"." << endl;
        inputFile.close();   // close the stream that did open
        outputFile.clear();
        return false;
    }

    // Postconditions: both streams open and ready
    assert(inputFile.is_open() && outputFile.is_open());
    return true;
}