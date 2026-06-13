#include <iostream>
using std::cout, std::endl;
#include <fstream>
using std::ifstream, std::ofstream;
#include "Token.h"
#include "Scanner.h"
#include "Parser.h"

string in_input(string filename) {
    ifstream in;
    in.open(filename);
    stringstream ss;
    ss << in.rdbuf();
    string input = ss.str();
    in.close();
    return input;
}

void print_vec_t(vector<Token> vec) {
    // cout << "vec size = " << vec.size() << endl;
    for (int i=0; i<vec.size(); i++) {
        cout << vec[i].toString() << endl;
    }
}

int main(int argc, char* argv[]) {
    // Scanner s = Scanner(" , , ");
    // Token t = s.scanToken();
    // cout << t.toString() << endl;
    // ofstream outfile("output.txt");
    string input = in_input(argv[1]);
    // cout << input << endl;
    Scanner s(input);
    vector<Token> vec = s.scan();
    // print_vec_t(vec);
    // for (int i=0; i<vec.size(); i++){
    //     outfile << vec[i].toString() << endl;
    // }
    // cout << "Total Tokens = " << s.num_tokens() << endl; 
    // outfile.close();
    Parser p = Parser(vec);
    DatalogProgram data = p.parse();
}