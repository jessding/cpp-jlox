#ifndef TOKEN_H
#define TOKEN_H

#include <string>
#include <any>
#include "tokentype.h"

class Token {
    public:
        const TokenType d_type;
        const std::string d_lexeme;
        const std::any d_literal;
        const int d_line;

        Token(TokenType type, std::string lexeme, std::any literal, int line) 
            : d_type{type}, d_lexeme{std::move(lexeme)}, d_literal{std::move(literal)}, d_line(line)
        {}

        std::string toString() const {
            std::string literal_text;

            switch (d_type) {
                case (IDENTIFIER):
                    literal_text = d_lexeme;
                    break;
                case (STRING):
                    literal_text = std::any_cast<std::string>(d_literal);
                    break;
                case (NUMBER):
                    literal_text = std::to_string(std::any_cast<double>(d_literal));
                    break;
                case (TRUE):
                    literal_text = "true";
                    break;
                case (FALSE):
                    literal_text = "false";
                    break;
                default:
                    literal_text = "nil";
            }

            return ::toString(d_type) + " " + d_lexeme + " " + literal_text;
        }
};

#endif