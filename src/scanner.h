#ifndef SCANNER_H
#define SCANNER_H

#include <string>
#include <string_view>
#include <map>
#include <vector>
#include "lox.h"
#include "token.h"

class Scanner {
    
    const std::string_view d_source;
    std::vector<Token> d_tokens;
    int d_start = 0;
    int d_current = 0;
    int d_line = 1;

    const std::map<std::string, TokenType> d_keywords =
    {
        {"and",    TokenType::AND},
        {"class",  TokenType::CLASS},
        {"else",   TokenType::ELSE},
        {"false",  TokenType::FALSE},
        {"for",    TokenType::FOR},
        {"fun",    TokenType::FUN},
        {"if",     TokenType::IF},
        {"nil",    TokenType::NIL},
        {"or",     TokenType::OR},
        {"print",  TokenType::PRINT},
        {"return", TokenType::RETURN},
        {"super",  TokenType::SUPER},
        {"this",   TokenType::THIS},
        {"true",   TokenType::TRUE},
        {"var",    TokenType::VAR},
        {"while",  TokenType::WHILE},
    };

    private:
        bool isAtEnd() {
            return d_current >= d_source.length();
        };

        char advance() {
            return d_source[d_current++];
        };

        void addToken(TokenType type, std::any literal) {
            std::string text{d_source.substr(d_start, d_current - d_start)};
            d_tokens.push_back(Token(type, std::move(text), std::move(literal), d_line));
        };

        void addToken(TokenType type) {
            addToken(type, nullptr);
        };

        bool match(char expected) {
            if (isAtEnd()) return false;
            if (d_source[d_current] != expected) return false;
            d_current++;
            return true;
        };

        char peek() {
            if (isAtEnd()) return '\0';
            return d_source[d_current];
        };

        void string() {
            while (peek() != '"' &&  !isAtEnd()) {
                if (peek() == '\n') d_line++;
                advance();
            }
            if (isAtEnd()) {
                Lox::error(d_line, "Unterminated string.");
                return;
            }
            // The closing ".
            advance();
            // Trim surrounding quotes
            std::string value{d_source.substr(d_start + 1, d_current - d_start - 2)};
            addToken(STRING, std::move(value));
        };

        bool isDigit(char c) {
            return c >= '0' && c <= '9';
        };

        bool isAlpha(char c) {
            return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
        };

        bool isAlphaNumeric(char c) {
            return isAlpha(c) || isDigit(c);
        }

        char peekNext() {
            if (d_current + 1 >= d_source.length()) return '\0';
            return d_source[d_current + 1];
        };

        void number() {
            while (isDigit(peek())) advance();
            // Look for a fractional part
            if (peek() == '.' && isDigit(peekNext())) {
                // Consume the "."
                advance();
                while (isDigit(peek())) advance();
            }
            addToken(NUMBER, std::stod(std::string{d_source.substr(d_start, d_current - d_start)}));
        };

        void identifier() {
            while (isAlphaNumeric(peek())) advance();
            std::string text{d_source.substr(d_start, d_current - d_start)};
            TokenType type;
            auto find = d_keywords.find(text);
            if (find == d_keywords.end()) {
                type = IDENTIFIER;
            } else type = find->second;

            addToken(type);
        };

        void scanToken() {
            char c = advance();
            switch (c) {
                case '(': addToken(LEFT_PAREN); break;
                case ')': addToken(RIGHT_PAREN); break;
                case '{': addToken(LEFT_BRACE); break;
                case '}': addToken(RIGHT_BRACE); break;
                case ',': addToken(COMMA); break;
                case '.': addToken(DOT); break;
                case '-': addToken(MINUS); break;
                case '+': addToken(PLUS); break;
                case ';': addToken(SEMICOLON); break;
                case '*': addToken(STAR); break;
                case '!':
                    addToken(match('=') ? BANG_EQUAL : BANG);
                    break;
                case '=':
                    addToken(match('=') ? EQUAL_EQUAL : EQUAL);
                    break;
                case '<':
                    addToken(match('=') ? LESS_EQUAL : LESS);
                    break;
                case '>':
                    addToken(match('=') ? GREATER_EQUAL : GREATER);
                    break;
                case '/':
                    if (match('/')) {
                    // A comment goes until the end of the line.
                    while (peek() != '\n' && !isAtEnd()) advance();
                    } else {
                    addToken(SLASH);
                    }
                    break;
                case ' ':
                case '\r':
                case '\t':
                    // Ignore whitespace.
                    break;

                case '\n':
                    ++d_line;
                    break;
                case '"': string(); break;

                default:
                    if (isDigit(c)) {
                        number();
                    } else if (isAlpha(c)) {
                        identifier();
                    } else {
                        Lox::error(d_line, "Unexpected character.");
                    }
                    break;
            }
        };

    public:
        Scanner(std::string_view source)
            : d_source{source}
        {}

        std::vector<Token> scanTokens() {
            while (!isAtEnd()) {
                d_start = d_current;
                scanToken();
            }
            d_tokens.push_back(Token(END_OF_FILE, "", nullptr, d_line));
            return d_tokens;
        };

    

};

#endif