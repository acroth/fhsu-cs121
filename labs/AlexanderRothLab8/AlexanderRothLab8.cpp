/*
    Author: Alexander Roth
    Date: 11-19-2026
    Purpose: Read one complete message, analyze its characters, search for a word or phrase, and create a short preview.
*/
#include <iostream>
#include <string>
#include <cctype>
#include <cassert>
using namespace std;

void analyzeMessage(const string& message);
void searchMessage(const string& message);
void createPreview(const string& message);

int main(){
    string message;
    // Read the full line
    cout << "Enter a message:\n";
    getline(cin, message);
    cout << endl;
    // Analyze the message for character counts
    analyzeMessage(message);
    cout << endl;
    // Search for a word or phrase in the message
    searchMessage(message);
    // Create a preview of the message
    cout << endl;
    createPreview(message);

    return 0;
}

void analyzeMessage(const string& message){
    int letterCount = 0;
    int digitCount = 0;
    int spaceCount = 0;
    int punctuationCount = 0;

    for (char c : message) {
        // Cast to unsigned char so the <cctype> functions are safe for any character
        unsigned char ch = static_cast<unsigned char>(c);

        if (isalpha(ch)) {
            letterCount++;
        }
        else if (isdigit(ch)) {
            digitCount++;
        }
        else if (c == ' ') {
            spaceCount++;
        }
        else if (ispunct(ch)) {
            punctuationCount++;
        }
    }

    // Each character is counted in at most one category
    assert(letterCount + digitCount + spaceCount + punctuationCount <= static_cast<int>(message.length()));

    cout << "MESSAGE ANALYSIS\n";
    cout << "Total characters:       " << message.length() << endl;
    cout << "Alphabetic characters:  " << letterCount << endl;
    cout << "Digits:                 " << digitCount << endl;
    cout << "Spaces:                 " << spaceCount << endl;
    cout << "Punctuation characters: " << punctuationCount << endl;
}

void searchMessage(const string& message){
    string target;

    cout << "Enter text to find: ";
    getline(cin, target);

    // find returns the starting index, or string::npos if not found
    size_t position = message.find(target);

    if (target.empty()) {
        cout << "No search text was entered.\n";
    }
    else if (position != string::npos) {
        // A found match must fit entirely inside the message
        assert(position + target.length() <= message.length());
        cout << "\"" << target << "\" was found at position " << position << ".\n";
    }
    else {
        cout << "\"" << target << "\" was not found in the message.\n";
    }
}

void createPreview(const string& message){
    string input;
    bool valid = false;
    int previewLength = 0;

    // Read the number as text, check every character, then convert
    while (!valid) {
        cout << "Enter the number of characters for the preview: ";
        getline(cin, input);

        valid = !input.empty();
        for (char c : input) {
            if (!isdigit(static_cast<unsigned char>(c))) {
                valid = false;
            }
        }

        if (valid && input.length() <= 9) {
            previewLength = stoi(input);
            // Range check (Exercise 10)
            if (previewLength < 1) {
                valid = false;
            }
        }
        else {
            valid = false;
        }

        if (!valid) {
            cout << "Please enter a whole number of 1 or more.\n";
        }
    }

    // Never extract past the end of the message
    size_t length = static_cast<size_t>(previewLength);

    // Valid length that stays inside the message
    assert(previewLength >= 1);
    assert(length <= message.length());

    // substr returns part of a string
    string preview = message.substr(0, length);

    // Preview is exactly the requested beginning portion
    assert(preview.length() == length);
    assert(message.compare(0, length, preview) == 0);
    if (length > message.length()) {
        length = message.length();
    }

    cout << "Preview: " << preview;
    cout << endl;
}