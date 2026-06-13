#pragma once
#include <iostream>
using std::cout, std::endl;
#include <fstream>
using std::ifstream, std::ofstream;
#include <set>
using std::set;
#include <string>
using std::string, std::to_string;
#include <map>
using std::map;
#include "Token.h"
#include "Scanner.h"
#include "Parser.h"
#include "Scheme.h"
#include "Tuple.h"
#include "Relation.h"
#include "Node.h"

class Graph {
    private:
        map<int,Node> nodes;

    public:
        Graph(int size) {
            for (int nodeID = 0; nodeID < size; nodeID++) {
                nodes[nodeID] = Node();
            }
        }

        void addEdge(int fromNodeID, int toNodeID) {
            nodes[fromNodeID].addEdge(toNodeID);
        }

        string toString() {
            string graph_string = "";
            // cout << "nodes.size(): " << nodes.size() << endl;
            int c=0;
            for (auto& pair: nodes) {
                // cout << "c: " << c << endl;
                string nodeID = to_string(pair.first);
                Node node = pair.second;
                // cout << "nodeID: " << nodeID << endl;
                graph_string += "R" + nodeID;
                graph_string += ":" + node.toString();
                if (c < nodes.size()-1) {
                    graph_string += "\n";
                }
                c++;
            }
            return graph_string;
        }

        map<int,Node>& get_nodes() {
            return nodes;
        } 

        void unvisit_graph() {
            for (auto& pair : nodes) {
                pair.second.visit_reset();
            }
        }
};