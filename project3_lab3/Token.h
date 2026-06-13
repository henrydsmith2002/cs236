#pragma once
#include <iostream>
using std::cout, std::endl;
#include <string>
using std::string;
#include <sstream>
using std::stringstream;

enum TokenType {
    COMMA,
    PERIOD,
    Q_MARK,
    LEFT_PAREN,
    RIGHT_PAREN,
    COLON,
    COLON_DASH,
    MULTIPLY,
    ADD,
    SCHEMES,
    FACTS,
    RULES,
    QUERIES,
    ID,
    STRING,
    COMMENT,
    UNDEFINED,
    END
};

class Token {
    private:
        //private vars
        TokenType type;
        string value;
        int line_num;

        //function to make enums into names
        string typeName(TokenType type) const {
            switch (type) {
                case COMMA: return "COMMA"; break;
                case PERIOD: return "PERIOD"; break;
                case Q_MARK: return "Q_MARK"; break;
                case LEFT_PAREN: return "LEFT_PAREN"; break;
                case RIGHT_PAREN: return "RIGHT_PAREN"; break;
                case COLON: return "COLON"; break;
                case COLON_DASH: return "COLON_DASH"; break;
                case MULTIPLY: return "MULTIPLY"; break;
                case ADD: return "ADD"; break;
                case SCHEMES: return "SCHEMES"; break;
                case FACTS: return "FACTS"; break;
                case RULES: return "RULES"; break;
                case QUERIES: return "QUERIES"; break;
                case ID: return "ID"; break;
                case STRING: return "STRING"; break;
                case COMMENT: return "COMMENT"; break;
                case UNDEFINED: return "UNDEFINED"; break;
                case END: return "END"; break;} return "";
        }

    public:
        //constructor
        Token(TokenType tp, string val, int ln) : type(tp), value(val), line_num(ln) {}

        //to string function
        string toString() const {
            string type_name = typeName(type);
            stringstream out;
            out << "(" << type_name << "," << "\"" << value << "\"" << "," << line_num << ")";
            return out.str();
        }

        TokenType get_type() const {
            return type;
        }
        string get_value() const {
            return value;
        }
};