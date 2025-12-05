// Copy your milestone 3 string.cpp here
#include "string.hpp"
#include <cstring>
#include <iostream>
#include <vector>

String::String() {          // default constructor
    stringSize = 1;             // intialize with null
    str = new char[stringSize];
    str[0] = '\0';
}

String::String(char ch) {       // constructor
    if (ch == '\0') {
        stringSize = 1;
        str = new char[stringSize];
        str[0] = '\0';
    } else {
        stringSize = 2;         // One char + null terminator
        str = new char[stringSize];
        str[0] = ch;
        str[1] = '\0';
    }
}

String::String(const char input[]) {    // string constuctor
    int length = std::strlen(input);    
    stringSize = length + 1;             
    str = new char[stringSize];       // exact mamory size
    std::strcpy(str, input);
}

String::String(const String& source) {
    stringSize = source.stringSize;
    str = new char[stringSize];
    std::strcpy(str, source.str);     // Copy
}

String::~String() {     //destructor
    delete[] str;
}

void String::swap(String& rhs) {            //string swap
    std::swap(str, rhs.str);
    std::swap(stringSize, rhs.stringSize);
}

String& String::operator=(String rhs) {         // Assignment operator
    swap(rhs);        
    return *this;     
}

int String::capacity() const {              // Returns maximum number of characters 
    return stringSize - 1;
}

int String::length() const {            // Returns actual number of characters in the string
    return std::strlen(str);
}

char& String::operator[](int index) {       // access characters at index
    return str[index];
}

char String::operator[](int index) const {              // access characters with const
    return str[index];
}

String& String::operator+=(const String& rhs) {         // Concatenation
    int newLength = length() + rhs.length();
    char* temp = new char[newLength + 1];            // Allocate new memory
    std::strcpy(temp, str);               // Copy current string
    std::strcat(temp, rhs.str);
    delete[] str;                         // destrctor to free memory
    str = temp;
    stringSize = newLength + 1;
    return *this;
}

String operator+(String lhs, const String& rhs) {           // Concatenation operator
    lhs += rhs;
    return lhs;
}

bool String::operator==(const String& rhs) const {          // Equality check
    return std::strcmp(str, rhs.str) == 0;
}

bool String::operator<(const String& rhs) const {           // Less-than check
    return std::strcmp(str, rhs.str) < 0;
}

String String::substr(int start, int end) const {           // Returns substring
    int len = length();
    if (start < 0 || start >= len || end < start) return String();
    if (end >= len) end = len - 1;
    int subLen = end - start + 1;
    char* temp = new char[subLen + 1];        // Allocate memory
    for (int i = 0; i < subLen; ++i)
        temp[i] = str[start + i];
    temp[subLen] = '\0';
    String result(temp);                   // Create String
    delete[] temp;                         // empty temp
    return result;
}

int String::findch(int start, char ch) const {      // Finds first occurrence of character
    for (int i = start; i < length(); ++i)
        if (str[i] == ch) return i;
    return -1;
}

int String::findstr(int start, const String& s) const {     // Finds first occurrence of substring
    int len = length();
    int slen = s.length();
    for (int i = start; i <= len - slen; ++i) {
        bool match = true;
        for (int j = 0; j < slen; ++j)
            if (str[i + j] != s.str[j]) {
                match = false;
                break;
            }
        if (match) return i;
    }
    return -1;
}

std::istream& operator>>(std::istream& in, String& s) {  // Input operator: reads one word into String
    char temp[1000];           // Temporary buffer any big number
    in >> temp;
    s = String(temp);
    return in;
}

std::ostream& operator<<(std::ostream& out, const String& s) {  // Output operator: prints String
    out << s.str; 
    return out; 
} 
bool operator==(const char lhs[], const String& rhs) {
    return String(lhs) == rhs;
}

bool operator==(char lhs, const String& rhs) {
    String temp(lhs);
    return temp == rhs;
}

bool operator<(const char lhs[], const String& rhs) {
    return String(lhs) < rhs;
}

bool operator<(char lhs, const String& rhs) {
    String temp(lhs);
    return temp < rhs;
}
bool operator<=(const String& lhs, const String& rhs) {
    return !(rhs < lhs);
}

bool operator!=(const String& lhs, const String& rhs) {
    return !(lhs == rhs);
}

bool operator>=(const String& lhs, const String& rhs) {
    return !(lhs < rhs);
}

bool operator>(const String& lhs, const String& rhs) {
    return rhs < lhs;
}
std::vector<String> String::split(char delimiter) const {
    std::vector<String> result;
    int start = 0;
    int pos = findch(start, delimiter);     // Find first occurrence of delimiter

    while (pos != -1) {
        result.push_back(substr(start, pos - 1));
        start = pos + 1;
        pos = findch(start, delimiter);         // Find next occurrence
    }
    
    result.push_back(substr(start, length() - 1));
    return result;
}
