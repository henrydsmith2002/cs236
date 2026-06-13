#pragma once
#include <iostream>
using std::cout, std::endl;
#include <string>
using std::string;
#include <cctype>
#include <vector>
using std::vector;
#include "Token.h"

class Scanner {
    private:

        string input;
        int line_num;
        int token_num;

        // void print_vec_t(vector<Token> vec) {
        //     // cout << "vec size: " << vec.size() << endl;
        //     for (int i=0; i<vec.size(); i++) {
        //         cout << vec[i].toString() << endl;
        //         }
        // }
        Token end() {
            // cout << "end" << endl;
            Token end = Token(END, "", line_num);
            return end;
        }
        Token comma() {
            // cout << "comma" << endl;
            input = input.substr(1);
            Token comma = Token(COMMA, ",", line_num);
            // cout << comma.toString() << endl;
            return comma;
        }
        Token period() {
            // cout << "period" << endl;
            input = input.substr(1);
            Token period = Token(PERIOD, ".", line_num);
            return period;
        }
        Token question_mark() {
            // cout << "q mark" << endl;
            input = input.substr(1);
            Token question_mark = Token(Q_MARK, "?", line_num);
            return question_mark;
        }
        Token left_paren() {
            // cout << "left_paren" << endl;
            input = input.substr(1);
            Token left_paren = Token(LEFT_PAREN, "(", line_num);
            return left_paren;
        }
        Token right_paren() {
            // cout << "right_paren" << endl;
            input = input.substr(1);
            Token right_paren = Token(RIGHT_PAREN, ")", line_num);
            return right_paren;
        }
        Token multiply() {
            // cout << "right_paren" << endl;
            input = input.substr(1);
            Token mult = Token(MULTIPLY, "*", line_num);
            return mult;
        }
        Token add() {
            // cout << "add" << endl;
            input = input.substr(1);
            Token add = Token(ADD, "+", line_num);
            return add;
        }
        Token colon() {
            // cout << "colon" << endl;
            input = input.substr(1);
            Token colon = Token(COLON, ":", line_num);
            // cout << colon.toString() << endl;
            return colon;
        }
        Token colon_dash() {
            // cout << "colon_dash" << endl;
            input = input.substr(2);
            Token colon_dash = Token(COLON_DASH, ":-", line_num);
            // cout << colon_dash.toString() << endl;
            return colon_dash;
        }
        Token facts() {
            // cout << "facts" << endl;
            Token facts = Token(FACTS, "Facts", line_num);
            // cout << facts.toString() << endl;
            return facts;
        }
        Token rules() {
            // cout << "rules" << endl;
            Token rules = Token(RULES, "Rules", line_num);
            return rules;
        }
        Token schemes() {
            // cout << "schemes" << endl;
            Token schemes = Token(SCHEMES, "Schemes", line_num);
            return schemes;
        }
        Token queries() {
            // cout << "queries" << endl;
            Token queries = Token(QUERIES, "Queries", line_num);
            return queries;
        }
        Token identifier(string inp) {
            // cout << "id" << endl;
            Token id = Token(ID, inp, line_num);
            return id;
        }
        Token string_token() {
            // cout << "string" << endl;
            int local_line_num = line_num; 
            string to_string = "'";
            input = input.substr(1);
            // bug in this while loop !!
            while (input[0]!='\'') {
                // cout << "to_string: " << to_string << endl;
                // cout << "input: " << input << endl;
                if (input[0]=='\n') {line_num++;}
                if (input == "") {
                    Token und = Token(UNDEFINED, to_string, local_line_num);
                    return und;
                }
                to_string = to_string + input[0];
                input = input.substr(1);
            }
            to_string = to_string + "'";
            input = input.substr(1);
            Token string_token = Token(STRING, to_string, local_line_num);
            return string_token;
        }
        Token comment() {
            // cout << "comment" << endl;
            string comment = "";
            while (input[0]!='\n') {
                comment += input[0];
                input = input.substr(1);
            }
            Token comment_token = Token(COMMENT, comment, line_num);
            return comment_token;
        }
        Token undefined(string und) {
            // cout << "und" << endl;
            input = input.substr(1);
            Token undefined = Token(UNDEFINED, und, line_num);
            // cout << undefined.toString() << endl;
            return undefined;
        }

    public:
        //constructor
        Scanner(const string& input) : input (input), line_num(1), token_num(0) {}

        //scanner func
        Token scanToken() {
            // get rid of white space
            while (isspace(input[0])){
                if (input[0]=='\n') {
                    line_num++; 
                    // cout << "line num up: " << line_num << endl;
                }
                input = input.substr(1);
                // cout << "rid of space" << endl;
            }
            token_num++;
            if (input=="") {return end();}
            else if (input[0] == ',') {return comma();}
            else if (input[0] == '.') {return period();}
            else if (input[0]=='?') {return question_mark();}
            else if (input[0]=='(') {return left_paren();}
            else if (input[0]==')') {return right_paren();}
            else if (input[0]=='*') {return multiply();}
            else if (input[0]=='+') {return add();}
            else if (input[0]==':' && input[1]!='-') {return colon();}
            else if (input[0]==':' && input[1]=='-') {return colon_dash();}
            else if (isalpha(input[0])) {
                string id = "";
                while (isalpha(input[0]) | isdigit(input[0])){
                    id = id + input[0];
                    input = input.substr(1);
                }
                if (id == "Facts") {return facts();}
                else if (id == "Rules") {return rules();}
                else if (id == "Schemes") {return schemes();}
                else if (id == "Queries") {return queries();}
                else {return identifier(id);}
            }
            else if (input[0]=='\'') {return string_token();}
            else if (input[0]=='#') {return comment();}
            else {
                string und(1,input[0]);
                return undefined(und);
            }
        }

        vector<Token> scan() {
            vector<Token> tokens;
            while (true) {
                Token to_push = scanToken();
                if (to_push.get_type()!=COMMENT){
                    tokens.push_back(to_push);
                }
                if (to_push.get_type() == END) {break;}
            }
            return tokens;
        }

        int num_tokens() {return token_num;}
};