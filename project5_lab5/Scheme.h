#pragma once
#include <iostream>
using std::endl, std::cout;
#include <vector>
using std::vector;
#include <string>
using std::string;

class Scheme {
    private:
        vector<string> names;
    public:
        Scheme(vector<string> names) : names(names) {}

        unsigned size() const {
            return names.size();
        }
        const string& at(int index) const {
            return names.at(index);
        }
        void push_back(string name) {
            names.push_back(name);
        }
        vector<string> get_names() {
            return names;
        }
};