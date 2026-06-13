#include <iostream>
using std::cout, std::endl;
#include <fstream>
using std::ifstream, std::ofstream;
#include "Token.h"
#include "Scanner.h"
#include "Parser.h"
#include "Scheme.h"
#include "Tuple.h"
#include "Relation.h"
#include "Database.h"
#include "Interpreter.h"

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
    string input = in_input(argv[1]);
    // cout << input << endl;
    Scanner s(input);
    vector<Token> vec = s.scan();
    Parser p = Parser(vec);
    DatalogProgram data = p.parse();
    // data.datalogProgram_print();
    Interpreter interpreter(data);
    interpreter.evaluate();
    // interpreter.get_database().print_database();
}











    // vector<string> names = {"ID","Name","Major"};
    // Scheme scheme(names);
    // Relation relation("Student", scheme);
    // vector<string> values[] = {
    //     {"'42'","'John'","'CS'"},
    //     {"'32'","'Bob'","'CS'"},
    //     {"'64'","'Eli'","'EE'"},
    //     {"'16'","'Jim'","'EE'"},
    // };
    // for (auto& value : values) {
    //     Tuple tuple(value);
    //     cout << tuple.toString(scheme) << endl;
    //     relation.addTuple(tuple);
    // }
    // cout << "relation:" << endl;
    // cout << relation.toString() << endl;
    // // Relation result = relation.select_same();
    // vector<int> ints = {1,0};
    // // Relation result = relation.project(ints);
    // vector<string> strings = {"O'Brien", "Books", "Lives"};
    // Relation result = relation.rename(strings);
    // cout << "result of operations:" << endl;
    // cout << result.toString() << endl;
    // vector<string> strings = {"O'Brien", "Books", "Lives"};