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
    // cout << endl << endl;
    // interpreter.print_relations();
    // interpreter.get_database().print_database();
    /*
    Scheme s1({"A","B"});
    Scheme s2({"B","C"});
    Scheme s3({"X","Y"});
    Scheme s4({"X","Y","Z"});

    Tuple t1({"'1'","'2'"});
    Tuple t2({"'3'","'4'"});
    Tuple t3({"'1'","'4'"});
    Tuple t4({"'1'","'2'","'4'"});

    // cout << Relation::joinable(s1,s2,t1,t2) << endl;
    // cout << Relation::joinable(s2,s3,t1,t2) << endl;
    // cout << Relation::joinable(s3,s4,t1,t4) << endl;
    // cout << Relation::joinable(s3,s4,t3,t4) << endl;

    Relation student_relation("students", Scheme({"ID","Name","Major"}));
    Relation course_relation("courses", Scheme({"ID","Course"}));
    Relation class_relation("classes", Scheme({"ID","Course", "Name"}));
    Relation elements_relation("elements", Scheme({"Fire","Water", "Air"}));


    vector<string> student_values[] = {
        {"'42'","'Ann'","'CS'"},
        {"'64'","'Ned'","'EE'"},
    };
        vector<string> course_values[] = {
        {"'42'","'CS 100'"},
        {"'32'","'CS 232'"},
    };
    vector<string> class_values[] = {
        {"'42'","'CS 100'", "'Ann'"},
        {"'64'","'CS 232'","'Ned'"},
    };
    vector<string> elements_values[] = {
        {"'Zuko'", "'Katara'", "'Aang'"},
        {"'Azula'", "'Paco'", "'Giatsu'"},
    };

    for (vector<string> value : student_values) {
        student_relation.addTuple(Tuple(value));
    }
    for (vector<string> value : course_values) {
        course_relation.addTuple(Tuple(value));
    }
    for (vector<string> value : class_values) {
        class_relation.addTuple(Tuple(value));
    }
    for (vector<string> value : elements_values) {
        elements_relation.addTuple(Tuple(value));
    }

    cout << student_relation.join(course_relation).toString() << endl;
    cout << class_relation.join(course_relation).toString() << endl;
    cout << elements_relation.join(student_relation).toString() << endl;
    */
}


