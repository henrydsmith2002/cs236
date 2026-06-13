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
        
        void addTuple(const Tuple& tuple) {
            // cout << "tuple to add: " << tuple.toString(scheme) << endl;
            // cout << "size before insert: " << tuples.size() << endl;
            tuples.insert(tuple);
            // cout << "size after insert: " << tuples.size() << endl;
        }
        string& relation_get_name() {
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
            // cout << "tuple.size(): " << tuples.size() << endl;
            if (has_var) {
                int c=0;
                for (Tuple tuple : tuples) {
                    // cout << "c: " << c << endl;
                    // cout << c << "<" << tuple.size()+1 << endl;
                    // cout << "was true!" << endl;
                    to_return += "  " + tuple.toString(scheme);
                    c++;
                    to_return += "\n";
                }
            }
            // if (!to_return.empty() && to_return.back() == '\n') {to_return.pop_back();}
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
                // cout << "before tuple.toString" << endl; 
                // cout << tuple.toString(scheme) << endl;
                // cout << "after tuple.toString" << endl;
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

        static bool joinable(const Scheme& left_scheme, const Scheme& right_scheme, const Tuple& left_tuple, const Tuple& right_tuple) {
            bool is_joinable = true;
            for (int left_ind = 0; left_ind < left_scheme.size(); ++left_ind) {
                const string& left_name = left_scheme.at(left_ind);
                const string& left_val = left_tuple.at(left_ind);
                // cout << "left name: " << left_name << " value: " << left_val << endl;
                for (int right_ind = 0; right_ind < right_scheme.size(); ++right_ind) {
                    const string& right_name = right_scheme.at(right_ind);
                    const string& right_val = right_tuple.at(right_ind);
                    // cout << "right name: " << right_name << " value: " << right_val << endl;
                    if (right_name == left_name) {
                        if (right_val != left_val) {
                            is_joinable = false;
                        }
                    }
                }
            }
            return is_joinable;
        }

        Relation join(Relation& right) {
            // cout << endl << endl; 
            // cout << "JOINING" << endl;
            Relation left = *this;
            // cout << "names: " << left.name << " " << right.name << endl;
            // cout << left.toString() << endl;
            // cout << endl;
            // cout << right.toString() << endl;
            // make new scheme
            bool schemes_have_shared = false;
            vector<string> new_scheme_names;
            for (int i=0; i<left.get_scheme().get_names().size(); i++) {
                new_scheme_names.push_back(left.get_scheme().get_names()[i]);
            }
            for (int i=0; i<right.get_scheme().get_names().size(); i++) {
                string to_add = right.get_scheme().get_names()[i];
                bool can_add = true;
                for (int j=0; j<new_scheme_names.size(); j++) {
                    if (new_scheme_names[j] == to_add) {
                        can_add = false;
                        schemes_have_shared = true;
                    }
                }
                if (can_add) {
                    new_scheme_names.push_back(right.get_scheme().get_names()[i]);
                }
            }
            for (int i=0; i<new_scheme_names.size(); i++) {
                // cout << "item " << i << ": " << new_scheme_names[i] << endl;
            }

            // make new relation
            Relation new_r("new " + left.name, Scheme(new_scheme_names));
            // cout << new_r.toString() << endl;

            // join if joinable
            if (schemes_have_shared) {
                // cout << "have shared" << endl;
                for (Tuple left_tuple : left.tuples) {
                    // cout << "left tuple: " << left_tuple.toString(left.scheme) << endl;
                    for (Tuple right_tuple : right.tuples) {
                        // cout << "right tuple: " << right_tuple.toString(right.scheme) << endl;
                        if (joinable(left.scheme, right.scheme, left_tuple, right_tuple)) {
                            // cout << "joinable" << endl;
                            vector<string> new_tuple;
                            for (int i=0; i<left_tuple.get_vals().size(); i++) {
                                new_tuple.push_back(left_tuple.get_vals()[i]);
                            }
                            for (int i=0; i<right_tuple.get_vals().size(); ++i) {
                                string right_attr = right.scheme.at(i);
                                string right_val = right_tuple.at(i);
                                bool is_shared = false;
                                for (int j=0; j<left.scheme.size(); ++j) {
                                    if (left.scheme.at(j) == right_attr) {is_shared = true;}
                                }
                                if (!is_shared) {
                                    new_tuple.push_back(right_val);
                                }
                            }
                            // for (int i=0; i<new_tuple.size(); i++) {
                            //     cout << "item " << i << ": " << new_tuple[i] << endl;
                            // }
                            Tuple tuple_to_add(new_tuple);
                            new_r.addTuple(tuple_to_add);
                        }
                        else {
                            // cout << "not joinable" << endl;
                        }
                    }
                }
            }
            else {
                // cout << "no shared" << endl;
                for (Tuple left_tuple : left.tuples) {
                    // cout << "left tuple: " << left_tuple.toString(left.scheme) << endl;
                    for (Tuple right_tuple : right.tuples) {
                        // cout << "right tuple: " << right_tuple.toString(right.scheme) << endl;
                        vector<string> new_tuple;
                        for (int i=0; i<left_tuple.get_vals().size(); i++) {
                            new_tuple.push_back(left_tuple.get_vals()[i]);
                        }
                        for (int i=0; i<right_tuple.get_vals().size(); i++) {
                            string to_add_t = right_tuple.get_vals()[i];
                            new_tuple.push_back(right_tuple.get_vals()[i]);
                        }
                            // for (int i=0; i<new_tuple.size(); i++) {
                            //     cout << "item " << i << ": " << new_tuple[i] << endl;
                            // }
                        Tuple tuple_to_add(new_tuple);
                        // cout << "added tuple: " << tuple_to_add.toString(new_r.get_scheme()) << endl;
                        new_r.addTuple(tuple_to_add);
                        // cout << new_r.toString() << endl;
                        }
                }
            }
            return new_r;
        }


        Relation rel_union(Relation& right) {
            Relation left = *this;
            vector<string> new_scheme_names;
            for (int i=0; i<left.get_scheme().get_names().size(); i++) {
                new_scheme_names.push_back(left.get_scheme().get_names()[i]);
            }
            Relation unioned_r(left.relation_get_name(), Scheme(new_scheme_names));
            for (Tuple left_tuple : left.tuples) {
                unioned_r.addTuple(left_tuple);
            }
            for (Tuple right_tuple : right.tuples) {
                unioned_r.addTuple(right_tuple);
            }
            return unioned_r;
        }
};