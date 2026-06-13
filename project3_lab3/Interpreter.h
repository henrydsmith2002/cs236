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
#include "Database.h"

class Interpreter {
    private:
        Database database;
        DatalogProgram prog;
    public:
        Interpreter(DatalogProgram prog) : database(), prog(prog) {}
        Database& get_database() {
            return database;
        }
        void eval_schemes() {
            for (int i=0; i<prog.get_schemes().size(); i++) {
                string r_name = prog.get_schemes()[i].pred_get_name();
                vector<Parameter> att_list = prog.get_schemes()[i].pred_get_parameters();
                vector<string> schemer;
                for (int j=0; j<att_list.size(); j++) {
                    schemer.push_back(att_list[j].par_to_string());
                }
                // cout << "made to new relation" << endl;
                Relation new_relation(r_name, schemer);
                // cout << "after new relation" << endl;
                // cout << new_relation.toString() << endl;
                // cout << "after print new relation" << endl;
                database.add_Relation(new_relation);
            }
        }

        void eval_facts() {
            for (int i=0; i<prog.get_facts().size(); i++) {
                string f_name = prog.get_facts()[i].pred_get_name();
                vector<Parameter> tup = prog.get_facts()[i].pred_get_parameters();
                for (int j=0; j<database.get_database().size(); j++) {
                    if (database.get_database()[j].relation_get_name() == f_name) {
                        vector<string> tup_strings;
                        for (int z=0; z<tup.size(); z++) {
                            tup_strings.push_back(tup[z].par_to_string());
                        }
                        Tuple new_tup(tup_strings);
                        database.get_database()[j].addTuple(new_tup);
                        // cout << "added new tuple: " << new_tup.toString(database.get_database()[j].get_scheme()) << endl;
                        break;
                    }
                }
            }
        }

        void print_query(Relation relation, Predicate query) {
            cout << query.pred_get_name() << "(";
            for (int i=0; i<query.pred_get_parameters().size(); i++) {
                cout << query.pred_get_parameters()[i].par_to_string();
                if (i<query.pred_get_parameters().size()-1) {
                    cout << ",";
                }
            }
            cout << ")? ";
            if (relation.get_tuples().size() != 0) {
                cout << "Yes(" << relation.get_tuples().size() << ")" << endl;
                cout << relation.toString();
            }
            else {cout << "No" << endl;}
        }

        void eval_queries() {
            vector<Predicate> queries = prog.get_queries();
            Relation r_to_use = database.get_database_copy()[0];
            for (int i=0; i<queries.size(); i++) {
                vector<Parameter> parameters = queries[i].pred_get_parameters();
                string q_name = queries[i].pred_get_name();
                for (int j=0; j<database.get_database().size(); j++) {
                    if (database.get_database()[j].relation_get_name() == q_name) {
                        r_to_use = database.get_database()[j];
                        break;
                    }
                    // else {Relation r_to_use = database.get_database()[j];}
                }
                vector<string> params_seen = {};
                for (int j=0; j<parameters.size(); j++) {
                    if (parameters[j].par_to_string()[0] == '\'') {
                        r_to_use = r_to_use.select_certain(j, parameters[j].par_to_string());
                        params_seen.push_back("");
                    }
                    else {
                        params_seen.push_back(parameters[j].par_to_string());
                        for (int z=0; z<params_seen.size(); z++) {
                            if (params_seen[j] == params_seen[z]) {
                                r_to_use = r_to_use.select_same(z,j);
                            }
                        }

                    }
                }
                // cout << "new relation before projections: " << endl;
                // cout << r_to_use.toString() << endl;
                vector<int> to_project;
                vector<string> new_params_seen;
                for (int j=0; j<params_seen.size(); j++){
                    // cout << "params_seen[j]: " << params_seen[j] << endl;
                    bool has_seen = false;
                    for (int z=0; z<new_params_seen.size(); z++) {
                        if (new_params_seen[z] == params_seen[j]) {
                            has_seen = true;
                        }
                    }
                    if (params_seen[j] != "" && has_seen == false) {
                        to_project.push_back(j);
                        new_params_seen.push_back(params_seen[j]);
                    }
                }
                r_to_use = r_to_use.project(to_project);
                // cout << "after projections: " << endl;
                // cout << r_to_use.toString() << endl;
                r_to_use = r_to_use.rename(new_params_seen);
                // cout << "after rename: " << endl;
                // cout << r_to_use.toString() << endl;
                print_query(r_to_use, queries[i]);
            }
        }

        void evaluate() {
            eval_schemes();
            eval_facts();
            eval_queries();
        }
};