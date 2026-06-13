#pragma once
#include <iostream>
using std::endl, std::cout;
#include <vector>
using std::vector;
#include <string>
using std::string;
#include "Scheme.h"

class Tuple {
    private:
        vector<string> values;
    public:
        Tuple(vector<string> values) : values(values) {}

        unsigned size() const {
            return values.size();
        }
        vector<string>& get_vals() {
            return values;
        }
        const string& at(int index) const {
            return values.at(index);
        }
        void push_back(string name) {
            values.push_back(name);
        }
        bool operator<(const Tuple t) const {
            return values < t.values;
        }
        string toString(Scheme scheme) {
            string to_return;
            for (unsigned i=0;i<scheme.size();i++) {
                to_return += scheme.at(i) + "=";
                to_return += values[i];
                if (i < scheme.size()-1) {
                    to_return += ", ";
                }
            }
            return to_return;
        }
};