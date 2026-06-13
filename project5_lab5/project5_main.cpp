#include <iostream>
using std::cout, std::endl;
#include <fstream>
using std::ifstream, std::ofstream;
#include <utility>
using std::pair;
#include "Token.h"
#include "Scanner.h"
#include "Parser.h"
#include "Scheme.h"
#include "Tuple.h"
#include "Relation.h"
#include "Interpreter.h"
#include "Node.h"
#include "Graph.h"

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
    // cout << endl << endl;
    // interpreter.print_relations();
    // interpreter.get_database().print_database();
}

    // Node node;
    // node.addEdge(4);
    // node.addEdge(8);
    // node.addEdge(2);
    // // cout << node.toString() << endl;
    // Graph graph(3);
    // graph.addEdge(1,2);
    // graph.addEdge(1,0);
    // graph.addEdge(0,1);
    // graph.addEdge(1,1);
    // // cout << graph.toString() << endl;


    // pair<string,vector<string>> ruleNames[] = {
    //     { "A", { "B", "C" } },
    //     { "B", { "A", "D" } },
    //     { "B", { "B" } },
    //     { "E", { "F", "G" } },
    //     { "E", { "E", "F" } },
    // };

    // vector<Rule> rules;

    // for (auto& rulePair : ruleNames) {
    //     string headName = rulePair.first;
    //     Rule rule;
    //     Predicate head;
    //     head.give_name(headName);
    //     rule.get_head() = head;
    //     vector<string> bodyNames = rulePair.second;
    //     for (auto& bodyName : bodyNames) {
    //         Predicate body;
    //         body.give_name(bodyName);
    //         rule.add_body(body);
    //     }
    //     rules.push_back(rule);
        
    // }

    // Graph graph2 = Interpreter::makeGraph(rules);
    // cout << graph2.toString() << endl;


