#include "utilities.hpp"
#include <fstream>
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: assembler input [output]\n";
        return 1;
    }

    std::ifstream infile(argv[1]);
    if (!infile) {
        std::cerr << "Error: cannot open input file\n";
        return 1;
    }

    std::ostream* out;
    std::ofstream outfile;
    if (argc >= 3) {
        outfile.open(argv[2]);
        if (!outfile) {
            std::cerr << "Error: cannot open output file\n";
            return 1;
        }
        out = &outfile;
    } else {
        out = &std::cout;
    }

    String token;
    while (infile >> token) {
        String infix(token);
        while (!(token == String(";"))) {
            infile >> token;
            infix += String(" ") + token;
        }

        String postfix = convertInfixToPostfix(infix);

        *out << "Infix Expression: " << infix << '\n';
        *out << '\n';
        *out << "Postfix Expression: " << postfix << '\n';
        *out << '\n';

        generateAssembly(postfix, *out);

        *out << '\n';
    }

    return 0;
}