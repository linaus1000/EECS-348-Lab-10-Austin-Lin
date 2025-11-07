// EECS 348 Lab 9
// Input: User inputed file of double numbers
// Output: The sum of each pair of double numbers
// ChatGPT helped with the addition and subtraction parts of the code
// Austin Lin
// Creation date: 11/5/2025

#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
using namespace std;

// Checks if the string is a valid double number
bool isValidDouble(const string &s) {
    if (s.empty()) return false;

    int i = 0;
    bool hasDot = false;
    bool hasDigitBeforeDot = false;
    bool hasDigitAfterDot = false;

    // Optional sign
    if (s[i] == '+' || s[i] == '-') {
        i++;
        if (i >= s.size()) return false;
    }

    for (; i < s.size(); i++) {
        char c = s[i];
        if (isdigit(c)) {
            if (!hasDot)
                hasDigitBeforeDot = true;
            else
                hasDigitAfterDot = true;
        } else if (c == '.') {
            if (hasDot) return false;
            hasDot = true;
            if (i == 0 || i == s.size() - 1) return false;
        } else {
            return false;
        }
    }

    if (hasDot)
        return hasDigitBeforeDot && hasDigitAfterDot;
    return hasDigitBeforeDot;
}

// Removes the leading zeros from integer part
string removeLeadingZeros(const string &num) {
    int i = 0;
    while (i < (int)num.size() - 1 && num[i] == '0') i++;
    return num.substr(i);
}

// Compares absolute values of two strings for the subtraction
int compareAbs(string a, string b) {
    // Removes leading zeros
    a = removeLeadingZeros(a);
    b = removeLeadingZeros(b);

    if (a.size() != b.size())
        return (a.size() > b.size()) ? 1 : -1;

    for (int i = 0; i < (int)a.size(); i++) {
        if (a[i] != b[i])
            return (a[i] > b[i]) ? 1 : -1;
    }
    return 0;
}

// Adds two positive integer strings
string addIntegerStrings(string a, string b) {
    string result = "";
    int carry = 0;

    int i = a.size() - 1;
    int j = b.size() - 1;

    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += a[i--] - '0';
        if (j >= 0) sum += b[j--] - '0';
        carry = sum / 10;
        result = (char)(sum % 10 + '0') + result;
    }
    return result;
}

// Subtracts b from a
string subtractIntegerStrings(string a, string b) {
    string result = "";
    int borrow = 0;

    int i = a.size() - 1;
    int j = b.size() - 1;

    while (i >= 0) {
        int diff = (a[i] - '0') - borrow;
        if (j >= 0) diff -= (b[j--] - '0');

        if (diff < 0) {
            diff += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }

        result = (char)(diff + '0') + result;
        i--;
    }

    return removeLeadingZeros(result);
}

// Adds two positive double strings
string addPositiveDoubles(string num1, string num2) {
    int dotPos1 = num1.find('.');
    int dotPos2 = num2.find('.');

    string int1 = (dotPos1 == string::npos) ? num1 : num1.substr(0, dotPos1);
    string frac1 = (dotPos1 == string::npos) ? "" : num1.substr(dotPos1 + 1);

    string int2 = (dotPos2 == string::npos) ? num2 : num2.substr(0, dotPos2);
    string frac2 = (dotPos2 == string::npos) ? "" : num2.substr(dotPos2 + 1);

    // Makes fractional parts the same length
    while (frac1.size() < frac2.size()) frac1 += '0';
    while (frac2.size() < frac1.size()) frac2 += '0';

    // Adds the fractional part
    string fracSum = "";
    int carry = 0;
    if (!frac1.empty()) {
        for (int i = (int)frac1.size() - 1; i >= 0; i--) {
            int sum = (frac1[i] - '0') + (frac2[i] - '0') + carry;
            carry = sum / 10;
            fracSum = (char)(sum % 10 + '0') + fracSum;
        }
    }

    // Adds the integer parts
    string intSum = addIntegerStrings(int1, int2);
    if (carry) intSum = addIntegerStrings(intSum, "1");

    if (!fracSum.empty())
        return intSum + "." + fracSum;
    else
        return intSum;
}

// Subtract two positive doubles
string subtractPositiveDoubles(string num1, string num2) {
    int dotPos1 = num1.find('.');
    int dotPos2 = num2.find('.');

    string int1 = (dotPos1 == string::npos) ? num1 : num1.substr(0, dotPos1);
    string frac1 = (dotPos1 == string::npos) ? "" : num1.substr(dotPos1 + 1);

    string int2 = (dotPos2 == string::npos) ? num2 : num2.substr(0, dotPos2);
    string frac2 = (dotPos2 == string::npos) ? "" : num2.substr(dotPos2 + 1);

    // Makes fractional parts to same length
    while (frac1.size() < frac2.size()) frac1 += '0';
    while (frac2.size() < frac1.size()) frac2 += '0';

    // Handles the fractional subtraction
    string fracDiff = "";
    int borrow = 0;
    if (!frac1.empty()) {
        for (int i = (int)frac1.size() - 1; i >= 0; i--) {
            int diff = (frac1[i] - '0') - (frac2[i] - '0') - borrow;
            if (diff < 0) {
                diff += 10;
                borrow = 1;
            } else {
                borrow = 0;
            }
            fracDiff = (char)(diff + '0') + fracDiff;
        }
    }

    // Handles the integer subtraction
    if (borrow) {
        // Borrows from integer part
        int1 = subtractIntegerStrings(int1, "1");
    }
    string intDiff = subtractIntegerStrings(int1, int2);

    // Removes the trailing zeros from fraction
    while (!fracDiff.empty() && fracDiff.back() == '0')
        fracDiff.pop_back();

    if (!fracDiff.empty())
        return intDiff + "." + fracDiff;
    else
        return intDiff;
}

// Add two doubles based off their signs
string addDoubleStrings(string num1, string num2) {
    bool neg1 = false, neg2 = false;

    if (num1[0] == '-') {
        neg1 = true;
        num1 = num1.substr(1);
    }
    if (num2[0] == '-') {
        neg2 = true;
        num2 = num2.substr(1);
    }

    string result;

    if (!neg1 && !neg2) {
        result = addPositiveDoubles(num1, num2);
    } else if (neg1 && neg2) {
        result = addPositiveDoubles(num1, num2);
        result = "-" + result;
    } else {
        // One positive, one negative
        int cmp = compareAbs(num1, num2);
        if (cmp == 0)
            return "0";
        else if (cmp > 0) {
            if (neg1)
                result = "-" + subtractPositiveDoubles(num1, num2);
            else
                result = subtractPositiveDoubles(num1, num2);
        } else {
            if (neg2)
                result = "-" + subtractPositiveDoubles(num2, num1);
            else
                result = subtractPositiveDoubles(num2, num1);
        }
    }

    return result;
}

int main() {
    // Opens the file
    string filename;
    cout << "Enter file name: ";
    cin >> filename;

    // If the file cannot be opens, shows an error
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: could not open file.\n";
        return 1;
    }

    // Reads through the file line by line
    string a, b;
    while (file >> a >> b) {
        cout << "Numbers: " << a << " , " << b << endl;

        if (!isValidDouble(a)) {
            cout << "Invalid number: " << a << endl;
            continue;
        }
        if (!isValidDouble(b)) {
            cout << "Invalid number: " << b << endl;
            continue;
        }

        // Does the addition and prints result
        string result = addDoubleStrings(a, b);
        cout << "Sum: " << result << endl << endl;
    }

    file.close();
    return 0;
}
