#pragma once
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

class Database {
    private:
        vector<Relation> database;
    public: 
        Database() : database() {} 
        int size() {
            return database.size();
        }
        vector<Relation>& get_database() {
            return database;
        }
        vector<Relation> get_database_copy() {
            return database;
        }
        void add_Relation(Relation relation) {
            database.push_back(relation);
        }
        Relation at(int index) {
            return database.at(index);
        }
        void print_database() {
            for (int i=0; i<database.size(); i++) {
                cout << database[i].toString() << endl;
            }
        }
};