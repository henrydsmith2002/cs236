#pragma once
#include <iostream>
using std::endl, std::cout;
#include <vector>
using std::vector;
#include <string>
using std::string;
#include <set>
using std::set;
#include "Scheme.h"
#include "Tuple.h"

class Relation {
    private:
        string name;
        Scheme scheme;
        set<Tuple> tuples;
    public:
        Relation (const string& name, const Scheme& scheme) : name(name), scheme(scheme) {}
        
        void addTuple(Tuple& tuple) {
            // cout << "tuple to add: " << tuple.toString(scheme) << endl;
            // cout << "size before insert: " << tuples.size() << endl;
            tuples.insert(tuple);
            // cout << "size after insert: " << tuples.size() << endl;
        }
        string relation_get_name() {
            return name;
        }
        set<Tuple>& get_tuples() {
            return tuples;
        }
        Scheme get_scheme() {
            return scheme;
        }
        string toString() {
            string to_return = "";
            // string to_return = name + "\n";
            // to_return += "scheme: ";
            // for (int i=0; i<scheme.size(); i++) {
            //     to_return += scheme.at(i) + " ";
            // }
            // to_return += "\n";
            bool has_var = false;
            for (int i=0; i<scheme.size();i++) {
                if (scheme.get_names()[i][0] != '\'') {has_var = true;}
            }
            int c = 0;
            // cout << "tuple.size(): " << tuples.size() << endl;
            if (has_var) {
                for (Tuple tuple : tuples) {
                    // cout << "c: " << c << endl;
                    // cout << c << "<" << tuple.size()+1 << endl;
                    if (c<tuples.size()+1) {
                        // cout << "was true!" << endl;
                        to_return += "  " + tuple.toString(scheme);
                        to_return += "\n";
                    } 
                    c++;
                }
            }
            // to_return.pop_back();
            return to_return;
        }
        Relation select_certain(int index, const string& value) const {
            Relation result(name, scheme);
            for (Tuple tuple : tuples) {
                if (tuple.at(index) == value) {
                    result.addTuple(tuple);
                }
            }
            return result;
        }
        Relation select_same(int ind1, int ind2) const {
            Relation result(name, scheme);
            for (Tuple tuple : tuples) {
                vector<string> vals = tuple.get_vals();
                if (vals[ind1] == vals[ind2]) {
                    result.addTuple(tuple);
                }
            }
            return result;
        }


        Relation project(vector<int> requirements) {
            // cout << endl << endl;
            // cout << "requirements: " << endl;
            // for (int i=0; i<requirements.size(); i++) {
            //     cout << requirements[i] << endl;
            // }
            vector<string> new_s_names;
            for (int i=0; i<requirements.size(); i++) {
                new_s_names.push_back(scheme.at(requirements[i]));
            }
            // cout << "size of new_s_names: " << new_s_names.size() << endl;
            Scheme new_s(new_s_names);
            Relation result(name, new_s);
            for (Tuple tuple : tuples) {
                // cout << tuple.toString(scheme) << endl;
                vector<string> to_add;
                for (int i=0; i<requirements.size(); i++) {
                    // cout << "tuple.at(" << requirements[i] << "): " << tuple.at(requirements[i]) << endl;
                    to_add.push_back(tuple.at(requirements[i]));
                }
                Tuple new_t(to_add);
                // cout << "new_t: " << new_t.toString(new_s) << endl;
                result.addTuple(new_t);
                // cout << "result: " << endl << result.toString() << endl;
                to_add.clear();
            }
            // cout << endl << endl;
            return result;
        }

        Relation rename(vector<string> names) {
            Scheme n_scheme(names);
            Relation result(name, n_scheme);
            for (Tuple tuple : tuples) {
                result.addTuple(tuple);
            }
            return result;
        }
};