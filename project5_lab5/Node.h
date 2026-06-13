#pragma once
#include <iostream>
using std::cout, std::endl;
#include <fstream>
using std::ifstream, std::ofstream;
#include <set>
using std::set;
#include <string>
using std::string, std::to_string;
#include "Token.h"
#include "Scanner.h"
#include "Parser.h"
#include "Scheme.h"
#include "Tuple.h"
#include "Relation.h"

class Node {
    private:
        set<int> adjacentNodeIDs;
        bool visited;
        int index_num;

    public:
        Node() : visited(false) {}

        void addEdge(int adjacentNodeID) {
            adjacentNodeIDs.insert(adjacentNodeID);
        }

        string toString() {
            string node_string = "";
            int c = 1;
            // cout << "size: " << adjacentNodeIDs.size() << endl;
            for (int nodeID : adjacentNodeIDs) {
                // cout << "nodeID: " << nodeID << endl;
                node_string += "R";
                node_string += to_string(nodeID);
                if (c < adjacentNodeIDs.size()) {
                    node_string += ",";
                }
                c++;
            }
            return node_string;
        }

        bool check_visited() {
            return visited;
        }

        void visit() {
            visited = true;
        }

        void visit_reset() {
            visited = false;
        }

        set<int>& get_adjacents() {
            return adjacentNodeIDs;
        }

        int& get_index_num() {
            return index_num;
        }

        bool depends_on_self() {
            bool dep = false;
            for (int ad : adjacentNodeIDs) {
                if (index_num == ad) {
                    dep = true;
                }
            }
            return dep;
        }

        bool operator<(const Node& other) const {
            return this->index_num < other.index_num;
        }
};