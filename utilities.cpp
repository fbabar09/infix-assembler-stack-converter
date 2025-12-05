#include "utilities.hpp"
#include <vector>

String convertInfixToPostfix(const String& expr) {
    Stack<String> s;
    std::vector<String> tokens = expr.split(' ');

    for (std :: size_t i = 0; i < tokens.size(); ++i) {
        String token = tokens[i];
        if (token == String(";")) break;

        if (token == String(")")) {
            String right = s.pop();
            String oper  = s.pop();
            String left  = s.pop();
            s.push(left + String(" ") + right + String(" ") + oper);
        }
        else if (!(token == String("("))) {
            s.push(token);
        }
    }
    return s.top();
}
String evaluate(String left, String oper, String right, std::ostream& out, int& tmpCounter) {
    ++tmpCounter;

    // Build TMPn
    String tmp("TMP");
    int n = tmpCounter;
    char digits[20];
    int idx = 0;

    if (n == 0) digits[idx++] = '0';
    else {
        while (n > 0) {
            digits[idx++] = char('0' + (n % 10));
            n /= 10;
        }
    }
    for (int i = idx - 1; i >= 0; --i) {
        tmp += String(digits[i]);
    }

    // Map operator to assembly mnemonic
    String opCode;
    if (oper == String("+"))      opCode = String("AD");
    else if (oper == String("-")) opCode = String("SB");
    else if (oper == String("*")) opCode = String("MU");
    else if (oper == String("/")) opCode = String("DV");

    // Output assembly (column formatting)
    out << "   LD" << "    " << left  << '\n';
    out << "   " << opCode << "    " << right << '\n';
    out << "   ST" << "    " << tmp << '\n';

    return tmp;
}