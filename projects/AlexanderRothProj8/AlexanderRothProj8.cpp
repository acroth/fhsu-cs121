/*
    Project 08: Text Message Organizer and Analyzer
    Student Name: Alexander Roth
    Date: 11-22-2026

    Directions:
    1. Complete every TODO section.
    2. Do not change the required function names or parameter lists.
    3. Add appropriate preconditions and postconditions for each function.
    4. Test every menu option and all required validation cases.
    5. Use the cited Chapter 8 examples and exercises as references.
       Adapt the relevant ideas; do not simply copy unrelated code.
*/

#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <cassert>

using namespace std;

// -----------------------------------------------------------------------------
// Function prototypes
// -----------------------------------------------------------------------------

// Validate and convert a complete line of text into an integer.
// Precondition: prompt is the text to show the user; minimum is the smallest
//               value the caller will accept.
// Postcondition: returns an integer >= minimum that the user entered. The user
//                is asked again until the input is a valid whole number that is
//                not smaller than minimum.
int readInteger(const string& prompt, int minimum);

// Display every stored message with its message number.
// Precondition: messages holds the stored messages (it may be empty).
// Postcondition: each message is printed as "Message n: text", numbered from 1.
//                messages is not changed.
void displayMessages(const vector<string>& messages);

// Ask for and return a valid message position.
// Precondition: messages is not empty.
// Postcondition: returns a vector index in the range 0 to messages.size() - 1
//                that matches the message number (1 to size) the user entered.
int selectMessage(const vector<string>& messages);

// Count and display the required character categories.
// Precondition: message is a stored message.
// Postcondition: displays the total, alphabetic, digit, space, and punctuation
//                counts. message is not changed.
void analyzeMessage(const string& message);

// Locate a word or phrase and report the result.
// Precondition: message is a stored message.
// Postcondition: displays the starting position of the first occurrence of the
//                text the user entered, or a not-found message. message is not
//                changed.
void searchMessage(const string& message);

// Replace only the first occurrence of the requested text.
// Precondition: message is a stored message.
// Postcondition: if the text to replace is found, its first occurrence is
//                replaced with the replacement text and the updated message is
//                displayed; otherwise message is unchanged.
void replaceText(string& message);

// Display a validated beginning portion of the message.
// Precondition: message is a stored message.
// Postcondition: displays the first n characters of message, where n is the
//                non-negative length the user entered, limited to the message
//                length. message is not changed.
void createPreview(const string& message);

// Allow valid insertion or erasure without changing the message
// when the request is invalid.
// Precondition: message is a stored message.
// Postcondition: if every position and length is valid, the text is inserted
//                or erased and the updated message is displayed; otherwise
//                message is unchanged and an error is displayed.
void editMessage(string& message);

int main()
{
    cout << "TEXT MESSAGE ORGANIZER\n\n";

    // Read the count as text and convert it, requiring at least five
    const int MIN_MESSAGES = 5;
    int messageCount = readInteger("Enter the number of messages: ", MIN_MESSAGES);

    vector<string> messages;
    messages.reserve(messageCount);

    // Read each complete message, including spaces and punctuation, and add it
    // to the end of the vector with push_back
    for (int i = 1; i <= messageCount; i++) {
        string message;
        cout << "Enter message " << i << ":\n";
        getline(cin, message);

        // Do not store an empty message.
        while (message.empty() && cin) {
            cout << "A message cannot be empty. Enter message " << i << ":\n";
            getline(cin, message);
        }
        messages.push_back(message);
    }

    assert(static_cast<int>(messages.size()) == messageCount);

    const int EXIT_CHOICE = 7;
    int choice = 0;

    // Repeat the menu after each selection until the user selects Exit.
    while (choice != EXIT_CHOICE && cin) {
        cout << "\n1. Display all messages\n"
             << "2. Analyze a message\n"
             << "3. Search a message\n"
             << "4. Replace text\n"
             << "5. Create a preview\n"
             << "6. Insert or erase text\n"
             << "7. Exit\n";
        choice = readInteger("Selection: ", 1);

        // Call the appropriate function for each valid selection.
        if (choice == 1) {
            displayMessages(messages);
        }
        else if (choice == 2) {
            analyzeMessage(messages.at(selectMessage(messages)));
        }
        else if (choice == 3) {
            searchMessage(messages.at(selectMessage(messages)));
        }
        else if (choice == 4) {
            replaceText(messages.at(selectMessage(messages)));
        }
        else if (choice == 5) {
            createPreview(messages.at(selectMessage(messages)));
        }
        else if (choice == 6) {
            editMessage(messages.at(selectMessage(messages)));
        }
        else if (choice != EXIT_CHOICE) {
            cout << "Invalid selection. Please choose 1 through 7.\n";
        }
    }

    // Closing message.
    cout << "Thank you for using the Text Message Organizer.\n";

    return 0;
}

// -----------------------------------------------------------------------------
// Function definitions
// -----------------------------------------------------------------------------

int readInteger(const string& prompt, int minimum)
{
    // Longest digit string accepted, so stoi cannot overflow an int.
    const int MAX_DIGITS = 9;

    while (true) {
        string input;
        cout << prompt;

        // If input has ended, stop asking and return the smallest legal value.
        if (!getline(cin, input)) {
            return minimum;
        }

        // Examine the text one character at a time
        // Spaces are ignored, one leading minus sign is allowed, and any
        // other non-digit character makes the input invalid.
        string digits;
        bool negative = false;
        bool valid = true;

        for (char c : input) {
            if (isdigit(static_cast<unsigned char>(c))) {
                digits += c;
            }
            else if (c == '-' && digits.empty() && !negative) {
                negative = true;
            }
            else if (c != ' ') {
                valid = false;
            }
        }

        if (!valid || digits.empty() || digits.length() > MAX_DIGITS) {
            cout << "Please enter a whole number.\n";
            continue;
        }

        // Convert the checked text to an integer.
        int value = stoi(digits);
        if (negative) {
            value = -value;
        }

        // Range check (Exercise 10).
        if (value < minimum) {
            cout << "Please enter a number of at least " << minimum << ".\n";
            continue;
        }

        assert(value >= minimum);
        return value;
    }
}

void displayMessages(const vector<string>& messages)
{
    // Traverse the vector using its current size
    for (size_t i = 0; i < messages.size(); i++) {
        cout << "Message " << (i + 1) << ": " << messages[i] << endl;
    }
}

int selectMessage(const vector<string>& messages)
{
    assert(!messages.empty());

    int count = static_cast<int>(messages.size());
    int messageNumber = readInteger("Select a message: ", 1);

    // readInteger guarantees the lower bound; check the upper bound here so
    // the program never accesses a position outside the vector
    while (messageNumber > count) {
        cout << "Please enter a message number from 1 to " << count << ".\n";
        messageNumber = readInteger("Select a message: ", 1);
    }

    // Convert the user-visible number (starting at 1) to a vector index
    // (starting at 0).
    int index = messageNumber - 1;

    assert(index >= 0 && index < count);
    return index;
}

void analyzeMessage(const string& message)
{
    int alphaCount = 0;
    int digitCount = 0;
    int spaceCount = 0;
    int punctCount = 0;

    // Classify the message one character at a time
    for (char c : message) {
        unsigned char ch = static_cast<unsigned char>(c);

        if (isalpha(ch)) {
            alphaCount++;
        }
        else if (isdigit(ch)) {
            digitCount++;
        }
        else if (c == ' ') {
            spaceCount++;
        }
        else if (ispunct(ch)) {
            punctCount++;
        }
    }

    // Each character is counted in at most one category.
    assert(alphaCount + digitCount + spaceCount + punctCount
           <= static_cast<int>(message.length()));

    cout << "Total characters: " << message.length() << endl;
    cout << "Alphabetic characters: " << alphaCount << endl;
    cout << "Digits: " << digitCount << endl;
    cout << "Spaces: " << spaceCount << endl;
    cout << "Punctuation characters: " << punctCount << endl;
}

void searchMessage(const string& message)
{
    string target;
    cout << "Enter the text to find: ";
    getline(cin, target);

    if (target.empty()) {
        cout << "No search text was entered.\n";
        return;
    }

    // find returns the starting index or string::npos
    size_t position = message.find(target);

    if (position != string::npos) {
        assert(position + target.length() <= message.length());
        cout << "\"" << target << "\" was found at position " << position << ".\n";
    }
    else {
        cout << "\"" << target << "\" was not found in the message.\n";
    }
}

void replaceText(string& message)
{
    string target;
    string replacement;

    cout << "Enter the text to replace: ";
    getline(cin, target);

    if (target.empty()) {
        cout << "No text was entered. The message was not changed.\n";
        return;
    }

    cout << "Enter the replacement text: ";
    getline(cin, replacement);

    // Find where the text begins (Exercise 08).
    size_t position = message.find(target);

    if (position == string::npos) {
        cout << "\"" << target << "\" was not found. The message was not changed.\n";
        return;
    }

    size_t oldLength = message.length();

    // Replace exactly target.length() characters starting at position
    message.replace(position, target.length(), replacement);

    assert(message.length() == oldLength - target.length() + replacement.length());

    cout << "Updated message:\n" << message << endl;
}

void createPreview(const string& message)
{
    // The preview length must not be negative.
    int previewLength = readInteger("Enter the preview length: ", 0);
    assert(previewLength >= 0);

    // Never go past the end of the message
    size_t length = static_cast<size_t>(previewLength);
    if (length > message.length()) {
        length = message.length();
    }

    assert(length <= message.length());

    // substr extracts the beginning portion
    string preview = message.substr(0, length);

    assert(preview.length() == length);

    cout << "Preview:\n" << preview << endl;
}

void editMessage(string& message)
{
    cout << "1. Insert text\n"
         << "2. Erase text\n";
    int operation = readInteger("Selection: ", 1);

    int messageLength = static_cast<int>(message.length());

    if (operation == 1) {
        // Insert: any position from 0 (front) to the length (end) is valid.
        int position = readInteger("Enter the insertion position: ", 0);

        if (position > messageLength) {
            cout << "Invalid position. It must be from 0 to " << messageLength
                 << ". The message was not changed.\n";
            return;
        }

        string newText;
        cout << "Enter the text to insert: ";
        getline(cin, newText);

        if (newText.empty()) {
            cout << "No text was entered. The message was not changed.\n";
            return;
        }

        assert(position >= 0 && position <= messageLength);

        // insert places the new text at the given position
        message.insert(position, newText);

        assert(message.length() == static_cast<size_t>(messageLength) + newText.length());
    }
    else if (operation == 2) {
        if (messageLength == 0) {
            cout << "The message is empty. Nothing can be erased.\n";
            return;
        }

        // Erase: the start must point at an existing character.
        int start = readInteger("Enter the starting position: ", 0);

        if (start >= messageLength) {
            cout << "Invalid position. It must be from 0 to " << (messageLength - 1)
                 << ". The message was not changed.\n";
            return;
        }

        // The count must be at least 1 and must not run past the end.
        int count = readInteger("Enter the number of characters to erase: ", 1);
        int maxCount = messageLength - start;

        if (count > maxCount) {
            cout << "Invalid length. At most " << maxCount
                 << " characters can be erased from position " << start
                 << ". The message was not changed.\n";
            return;
        }

        assert(start >= 0 && count >= 1 && start + count <= messageLength);

        // erase removes count characters starting at start
        message.erase(start, count);

        assert(message.length() == static_cast<size_t>(messageLength - count));
    }
    else {
        cout << "Invalid selection. The message was not changed.\n";
        return;
    }

    cout << "Updated message:\n" << message << endl;
}