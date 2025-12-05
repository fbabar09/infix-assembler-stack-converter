#ifndef UTILITIES_HPP
#define UTILITIES_HPP

#include "string.hpp"
#include "stack.hpp"

// Convert a fully parenthesized infix expression to postfix
String convertInfixToPostfix(const String& expr);

// Generate assembly code from a postfix expression
String generateAssembly(const String& postfix, std::ostream& out);
String evaluate(String left, String oper, String right, std::ostream& out, int& tmpCounter);

#endif
