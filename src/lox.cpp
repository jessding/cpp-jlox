#include <cstring>
#include <fstream>
#include <iostream>
#include <string_view>
#include <vector>

#include <scanner.h>
#include <token.h>

void Lox::report(int line, std::string_view where, std::string_view message) {
    std::cerr << "[line " << line << "] error" << where << ": " << message << std::endl;
    s_hadError = true;
}

void Lox::error(int line, std::string_view message) {
    report(line, " ", message);
}

void Lox::run(std::string_view source) {
    Scanner scanner {source};
    std::vector<Token> tokens = scanner.scanTokens();

    for (const Token& token : tokens) {
        std::cout << token.toString() << std::endl;
    }
}

void Lox::runFile(std::string_view path) {
    std::ifstream file{path.data(), std::ios::in | std::ios::binary | std::ios::ate};
    if (!file) {
    std::cerr << "Failed to open file " << path << ": "
            << std::strerror(errno) << "\n";
        std::exit(74);
    };

    std::string contents;
    contents.resize(file.tellg());

    file.seekg(0, std::ios::beg);
    file.read(contents.data(), contents.size());

    run(contents);

    if (s_hadError) std::exit(65);
}

void Lox::runPrompt() {
    for (;;) {
        std::cout << "> ";
        std::string line;
        if (!std::getline(std::cin, line)) break;
        run(line);
        s_hadError = false;
    }
}

int Lox::main(int argc, char* argv[]) {
    if (argc > 2) {
        std::cout << "Usage: jlox [script] \n" << std::endl;
        std::exit(64);
    } else if (argc == 2) {
        runFile(argv[1]);
    } else runPrompt();
}

int main(int argc, char* argv[]) {
    Lox lox;
    lox.main(argc, argv);
    return 0;
}
