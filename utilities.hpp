#ifndef UTILITIES_HPP
#define UTILITIES_HPP

#include "string.hpp"
#include "stack.hpp"

// A fully parenthesized infix expression to postfix
String convertInfixToPostfix(const String& expr);

// Assembly code from a postfix expression
String generateAssembly(const String& postfix, std::ostream& out);
String evaluate(String left, String oper, String right, std::ostream& out, int& tmpCounter);

#endif
