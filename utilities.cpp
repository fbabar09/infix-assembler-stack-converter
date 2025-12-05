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
