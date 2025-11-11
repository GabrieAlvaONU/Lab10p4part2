#include <iostream>   // For input (cin) and output (cout)
#include <cmath>      // Includes math functions (not directly needed here, but fine to include)
#include <string>     // Allows use of the string type and string functions
using namespace std;  // Lets us use standard library names (like cout) without writing std::

// --------------------------------------------------------------------
// FUNCTION DECLARATIONS (prototypes)
// These tell the compiler about the functions before they’re used in main().
// --------------------------------------------------------------------
bool isNumeric(string s);                 // Checks if all characters in the string are digits (0–9)
bool isCorrectLength(string s);           // Checks if the card number has exactly 16 digits
bool isCardValid(int digits[], int size); // Checks if the number is valid using the Luhn algorithm

// --------------------------------------------------------------------
// MAIN FUNCTION — program execution starts here
// --------------------------------------------------------------------
int main() {
    while (true) { // Loop forever until the user chooses to quit
        cout << "Enter 16-digit credit card # or Q to quit: ";
        string input;   // String to store user’s input (e.g., “1234567890123456” or “Q”)
        cin >> input;   // Read the input from the user

        // -------------------------------------------------------------
        // Check if the user wants to quit the program
        // -------------------------------------------------------------
        if (input == "Q" || input == "q") {
            break;  // Exit the while loop, ending the program
        }
       
        // -------------------------------------------------------------
        // Check if the input contains only numeric characters (0–9)
        // -------------------------------------------------------------
        if (!isNumeric(input)) {
            cout << "Error - card number must contain only digits.\n";
            continue; // Skip to the next loop iteration (ask again)
        }
        // -------------------------------------------------------------
        // Check if the input is exactly 16 digits long
        // -------------------------------------------------------------
        if (!isCorrectLength(input)) {
            cout << "Error - card number must contain 16 digits.\n";
            continue; // Skip to the next loop iteration (ask again)
        }

        // -------------------------------------------------------------
        // Convert the string input into an array of integer digits
        // Example: input "1234" becomes digits[] = {1, 2, 3, 4}
        // -------------------------------------------------------------
        int digits[16];  // Array to hold each individual digit as an integer
        for (int i = 0; i < 16; i++) {
            digits[i] = input[i] - '0';  // Convert character to integer by subtracting ASCII value of '0'
        }

        // -------------------------------------------------------------
        // Check if the card is valid using the Luhn algorithm
        // -------------------------------------------------------------
        if (isCardValid(digits, 16)) {
            cout << "Card is valid.\n";     // If checksum passes
        }
        else {
            cout << "Card is not valid.\n"; // If checksum fails
        }
    } // End of while loop
}

// --------------------------------------------------------------------
// FUNCTION: isNumeric
// PURPOSE:  Checks if every character in the input string is a digit (0–9)
// RETURNS:  true if all characters are digits, false otherwise
// --------------------------------------------------------------------
bool isNumeric(string s) {
    for (int i = 0; i < s.length(); i++) {
        // Check if character is outside the range '0'–'9'
        if (s[i] < '0' || s[i] > '9') {
            return false; // Found a non-digit, so return false
        }
    }
    return true; // All characters were digits
}

// --------------------------------------------------------------------
// FUNCTION: isCorrectLength
// PURPOSE:  Checks if the string has exactly 16 characters
// RETURNS:  true if length is 16, false otherwise
// --------------------------------------------------------------------
bool isCorrectLength(string s) {
    return s.length() == 16; // Returns true if 16 digits, false if not
}

// --------------------------------------------------------------------
// FUNCTION: isCardValid
// PURPOSE:  Uses the Luhn algorithm to verify if the credit card number is valid.
// --------------------------------------------------------------------
bool isCardValid(int digits[], int size) {
    int sum = 0; // Variable to hold the total sum for the checksum

    // Loop through the digits starting from the rightmost digit
    for (int i = size - 1; i >= 0; i--) {
        int digit = digits[i]; // Get the current digit

        // (size - 1 - i) gives the position from the right (0 = last digit)
        // Double every second digit from the right
        if ((size - 1 - i) % 2 == 1) {
            digit *= 2;        // Double the digit
            if (digit > 9)     // If result is two digits, subtract 9
                digit -= 9;    // (Same as adding the two digits together)
        }

        // Add the processed digit to the running total
        sum += digit;
    }

    // The number is valid if the total sum is a multiple of 10
    return (sum % 10 == 0);
}
