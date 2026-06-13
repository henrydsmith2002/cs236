#pragma once
#include <iostream>
using std::cout, std::endl;
#include <fstream>
using std::ifstream, std::ofstream;
#include <stack>
using std::stack;
#include <algorithm>
using std::sort;
#include "Token.h"
#include "Scanner.h"
#include "Parser.h"
#include "Scheme.h"
#include "Tuple.h"
#include "Relation.h"
#include "Database.h"
#include "Graph.h"
#include "Node.h"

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
            // cout << relation.toString() << endl;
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

        void eval_rules(vector<stack<Node*>> sccs, Graph graph) {
            set<Node*> evaluated_nodes;
            for (int scc_ind=0; scc_ind<sccs.size(); scc_ind++) {
                vector<Node*> scc_vec;
                stack<Node*>& scc_stack = sccs[scc_ind];
                while (!scc_stack.empty()) {
                    scc_vec.push_back(scc_stack.top());
                    // cout << "added to scc_vec: " << scc_stack.top()->get_index_num() << endl;
                    scc_stack.pop();
                }
                cout << "SCC: ";
                sort(scc_vec.begin(), scc_vec.end(), [](Node* a, Node* b) {
                    return a->get_index_num() < b->get_index_num();
                });
                for (int r=0; r<scc_vec.size(); r++) {
                    evaluated_nodes.insert(scc_vec[r]);
                    cout << "R" << scc_vec[r]->get_index_num();
                    if (r<scc_vec.size()-1) {cout << ",";}
                }
                cout << endl;
                // cout << "evaluated_nodes: " << endl;
                // for (Node* node_copy : evaluated_nodes) {
                //     cout << node_copy->get_index_num() << endl;
                // }
                // cout << endl;
                bool break_early = false;
                Node* node_to_check = &graph.get_nodes()[scc_vec[0]->get_index_num()];
                int adj_count = scc_vec.size();
                // cout << "initial adj_count: " << adj_count << endl << endl;
                // cout << "what's in scc_vec: " << endl;
                // for (int b=0; b<scc_vec.size(); b++) {
                //     cout << "scc_vec " << b << ": " << scc_vec[b]->get_index_num() << endl;
                // }
                // cout << endl;
                // cout << "if depends on self: " << scc_vec[0]->depends_on_self() << endl;
                if (adj_count == 1 && !scc_vec[0]->depends_on_self()) {
                    // cout << "made break_early true" << endl;
                    break_early = true;
                }
                // cout << "break early: " << break_early << endl;

                // from old 
                bool has_changed = true;
                int passes = 0;
                vector<Relation> final_rels;
                while (has_changed) {
                    // cout << "check has_changed: " << has_changed << endl;
                    // first count
                    int num_tuples_start = 0;
                    // cout << "first counting" << endl;
                    vector<Relation> rels_to_count = database.get_database_copy();
                    for (int i=0; i<rels_to_count.size(); i++) {
                        // cout << "inside at all" << endl;
                        for (Tuple tuple : rels_to_count[i].get_tuples()) {
                            // cout << num_tuples_start << endl;
                            num_tuples_start++;
                        }
                    }

                    vector<Rule> rulers = prog.get_rules();
                    vector<Rule> rules;
                    for (int i=0; i<scc_vec.size(); i++) {
                        Rule rule_to_eval = rulers[scc_vec[i]->get_index_num()];
                        rules.push_back(rule_to_eval);
                    }
                    // cout << "at rules" << endl;
                    for (int i=0; i<rules.size(); i++) {
                        // cout << rules[i].rule_to_string() << endl;
                    }
                    // vector<Relation> int_rs;
                    // for each rule
                    for (int i=0; i<rules.size(); i++) {
                        cout << rules[i].rule_to_string() << endl;
                        vector<Relation> int_rs;
                        // cout << endl << "on rule: " << rules[i].get_head().pred_get_name() << endl << endl;
                        // eval the predicates in the rule starting from the right
                        vector<Predicate> body = rules[i].get_rule_bodies(); 
                        Relation rule_r = database.get_database_copy()[0];
                        // cout << "body: " << endl;
                        // for (int j=0; j<body.size(); j++) {
                        //     cout <<  "  " << body[j].predicate_to_string() << endl;
                        // }
                        // for each pred in body
                        for (int j=body.size()-1; j>=0; j--) {
                            // cout << "inside bodies loop" << endl;
                            // cout << body[j].predicate_to_string() << endl;
                            vector<Parameter> parameters = body[j].pred_get_parameters();
                            // cout << j << ": ";
                            // cout << body[j].predicate_to_string() << endl;
                            Relation rule_r = database.get_database_copy()[0];
                            // cout << "body.size(): " << body.size() << endl;
                            for (int z=body[j].pred_get_parameters().size(); z>=0; z--) {
                                // vector<Parameter> parameters = body[j].pred_get_parameters();
                                string q_name = body[j].pred_get_name();
                                // cout << "on:-> " << body[j].predicate_to_string() << endl;
                                for (int c=0; c<database.get_database().size(); c++) {
                                    if (database.get_database()[c].relation_get_name() == q_name) {
                                        rule_r = database.get_database()[c];
                                        // cout << "matched relation: " << endl;
                                        // cout << rule_r.toString() << endl;
                                        break;
                                    }
                                // else {Relation rule_r = database.get_database()[c];}
                                }
                            }
                                // cout << "relation before selects: " << endl;
                                // cout << rule_r.toString() << endl;
                            vector<string> params_seen = {};
                            for (int a=0; a<parameters.size(); a++) {
                                if (parameters[a].par_to_string()[0] == '\'') {
                                    rule_r = rule_r.select_certain(a, parameters[a].par_to_string());
                                    params_seen.push_back("");
                                }
                                else {
                                    params_seen.push_back(parameters[a].par_to_string());
                                    for (int b=0; b<params_seen.size(); b++) {
                                        if (params_seen[b] == params_seen[a]) {
                                            rule_r = rule_r.select_same(b,a);
                                        }
                                    }
                                }
                            }
                            // params_seen prints statement 
                            // cout << "params_seen: " << endl;
                            // for (int g=0; g<params_seen.size(); g++) {
                            //     cout << params_seen[g] << endl;
                            // }
                            // cout << "new relation after selects: " << endl;
                            // cout << rule_r.toString() << endl;
                            vector<int> to_project;
                            vector<string> new_params_seen;
                            for (int a=0; a<params_seen.size(); a++){
                                // cout << "params_seen[j]: " << params_seen[j] << endl;
                                bool has_seen = false;
                                for (int z=0; z<new_params_seen.size(); z++) {
                                    if (new_params_seen[z] == params_seen[a]) {
                                        has_seen = true;
                                    }
                                }
                                if (params_seen[a] != "" && has_seen == false) {
                                    to_project.push_back(a);
                                    new_params_seen.push_back(params_seen[a]);
                                }
                            }
                            rule_r = rule_r.project(to_project);
                            // cout << "after projections: " << endl;
                            // cout << rule_r.toString() << endl;
                            rule_r = rule_r.rename(new_params_seen);
                            // cout << "after rename, rule_r to add: " << endl;
                            // cout << rule_r.toString() << endl;
                            // cout << "add to int_rs" << endl;
                            int_rs.push_back(rule_r);
                        }
                    
                        // cout << "int_rs after filling: " << endl;
                        // cout << "int_rs.size(): " << int_rs.size() << endl;
                        // for (int i=0; i<int_rs.size(); i++) {
                        //     cout << int_rs[i].toString() << endl;
                        // }

                        // now we join the relations
                        Relation rel_after_join = int_rs[int_rs.size()-1];
                        // cout << "rel_after_join first: " << endl;
                        // cout << rel_after_join.toString() << endl;
                        for (int d=int_rs.size()-1; d>-1; d--) {
                            // cout << "join: int_rs[" << d << "]: " << endl;
                            // cout << int_rs[d].toString() << endl;
                            // cout << "with: rel_after_join:" << endl;
                            // cout << rel_after_join.toString() << endl;
                            rel_after_join = rel_after_join.join(int_rs[d]);
                            // cout << "result rel_after_join " << d << ": " << endl;
                            // cout << rel_after_join.toString() << endl << endl;
                        }
                        // cout << "leaves join loop" << endl;
                        // project columns that appear in the head predicate
                        Predicate head_pred = rules[i].get_head();
                        // cout << "head: " << head_pred.predicate_to_string() << endl;
                        vector<int> vec_to_project;
                        for (int e=0; e<head_pred.pred_get_parameters().size(); e++) {
                            // cout << "head param: " << head_pred.pred_get_parameters()[e].par_to_string() << endl;
                            for (int f=0; f<rel_after_join.get_scheme().size(); f++) {
                                // cout << "scheme param: " << rel_after_join.get_scheme().get_names()[f] << endl;
                                if (rel_after_join.get_scheme().get_names()[f] == head_pred.pred_get_parameters()[e].par_to_string()) {
                                    vec_to_project.push_back(f);
                                }
                            }
                        }
                        // cout << "vec_to_project" << endl;
                        // for (int h=0; h<vec_to_project.size(); h++) {
                        //     cout << vec_to_project[h] << endl;
                        // }
                        Relation rel_after_project = rel_after_join.project(vec_to_project);
                        // cout << "rel_after_project: " << endl;
                        // cout << rel_after_project.toString() << endl;

                        // rename to match name of head
                        vector<string> to_make_scheme;
                        string head_name = head_pred.pred_get_name();
                        for (int v=0; v<database.get_database().size(); v++) {
                            if (database.get_database()[v].relation_get_name() == head_name) {
                                to_make_scheme = database.get_database()[v].get_scheme().get_names();
                            }
                        }
                        rel_after_project.relation_get_name() = head_name;
                        rel_after_project = rel_after_project.rename(to_make_scheme);
                        // cout << "rel_after_project after rename: " << endl;
                        // cout << rel_after_project.toString() << endl;

                        // union with the relation that has the same name :)
                        // cout << "union" << endl;
                        for (int u=0; u<database.get_database().size(); u++) {
                            // cout << "inside checking if new" << endl;
                            if (database.get_database_copy()[u].relation_get_name() == head_name) {
                                // cout << "in added tuples printing" << endl;
                                // print out added tuples, loop through and see if they were added
                                for (Tuple new_tuple : rel_after_project.get_tuples()) {
                                    bool added = true;
                                    for (Tuple old_tuple : database.get_database()[u].get_tuples()) {
                                        if (new_tuple == old_tuple) {
                                            added = false;
                                        }
                                    }
                                    if (added) {
                                        cout << "  " << new_tuple.toString(rel_after_project.get_scheme()) << endl;
                                    }
                                }

                                database.get_database()[u] = database.get_database()[u].rel_union(rel_after_project);
                                Relation final_relation = database.get_database()[u];
                                // cout << final_relation.toString() << endl;
                            }
                        }
                    }
                    // last count
                    int num_tuples_end = 0;
                    // cout << "last counting" << endl;
                    vector<Relation> rels_to_count_end = database.get_database_copy();
                    for (int i=0; i<rels_to_count_end.size(); i++) {
                        // cout << "last inside at all" << endl;
                        for (Tuple tuple : rels_to_count_end[i].get_tuples()) {
                            // cout << num_tuples_end << endl;
                            num_tuples_end++;
                        }
                    }
                    passes++;
                    // cout << "passes: " << passes << endl;
                    // cout << "check if start and end are equal" << endl;
                    // cout << "start " << num_tuples_start << " == " << "end " << num_tuples_end << endl;
                    if (num_tuples_end == num_tuples_start) {
                        has_changed = false;
                        vector<Relation> rels_to_out = database.get_database_copy();
                        // for (int f=0; f<rels_to_out.size(); f++) {
                        //     cout << f << endl;
                        //     cout << rels_to_out[f].toString() << endl;
                        // }
                        for (int s=0; s<rules.size(); s++) {
                            // cout << rules[s].rule_to_string() << endl;
                            for (int z=0; z<rels_to_out.size(); z++) {
                                // cout << rules[s].get_head().predicate_to_string() << " == " << rels_to_out[z].relation_get_name() << endl;
                                if (rules[s].get_head().pred_get_name() == rels_to_out[z].relation_get_name()) {
                                    // cout << rels_to_out[z].toString();
                                }
                            }
                        }
                        for (int s=0; s<rules.size(); s++) {
                            // cout << rules[s].rule_to_string() << endl;
                        }
                        cout << passes << " passes: ";
                        for (int r=0; r<scc_vec.size(); r++) {
                            cout << "R" << scc_vec[r]->get_index_num();
                            if (r<scc_vec.size()-1) {cout << ",";}
                        }
                        cout << endl;
                        break_early = false;
                        // cout << "has changed: " << has_changed << endl;
                    }
                    if (break_early) {
                        // cout << "broke early" << endl;
                        cout << passes << " passes: ";
                        for (int r=0; r<scc_vec.size(); r++) {
                            cout << "R" << scc_vec[r]->get_index_num();
                            if (r<scc_vec.size()-1) {cout << ",";}
                        }
                        cout << endl;
                        break;
                    }
                }
            }
        }

        void print_relations() {
            vector<Relation> rels = database.get_database_copy();
            for (int i=0; i<rels.size(); i++) {
                cout << rels[i].toString() << endl;
            }
        }

        static Graph makeGraph(vector<Rule>& rules) {
            Graph graph(rules.size());
            map<int,Node>& map1 = graph.get_nodes();
            int c = 0;
            for (auto& pair : map1) {
                pair.second.get_index_num() = c;
                c++;
            }
            for (int i=0; i<rules.size(); i++) {
                Rule rule1 = rules[i];
                vector<Predicate> bodies1 = rule1.get_rule_bodies();
                // cout << "from rule R" << i << ": " << rule1.rule_to_string() << endl;
                for (int j=0; j<bodies1.size(); j++) {
                    // cout << "from body predicate: " << bodies1[j].predicate_to_string() << endl;
                    for (int z=0; z<rules.size(); z++) {
                        // cout << "to rule R" << z << ": " << rules[z].rule_to_string() << endl;
                        if (bodies1[j].pred_get_name() == rules[z].get_head().pred_get_name()) {
                            // cout << "dependency found: (R" << i << ",R" << z << ")" << endl;
                            graph.addEdge(i,z);
                        }
                    }
                }
            }
            return graph;
        }

        static Graph makeReverseGraph(vector<Rule>& rules) {
            Graph graph(rules.size());
            map<int,Node>& map1 = graph.get_nodes();
            int c = 0;
            for (auto& pair : map1) {
                pair.second.get_index_num() = c;
                c++;
            }
            for (int i=0; i<rules.size(); i++) {
                Rule rule1 = rules[i];
                vector<Predicate> bodies1 = rule1.get_rule_bodies();
                // cout << "from rule R" << i << ": " << rule1.rule_to_string() << endl;
                for (int j=0; j<bodies1.size(); j++) {
                    // cout << "from body predicate: " << bodies1[j].predicate_to_string() << endl;
                    for (int z=0; z<rules.size(); z++) {
                        // cout << "to rule R" << z << ": " << rules[z].rule_to_string() << endl;
                        if (bodies1[j].pred_get_name() == rules[z].get_head().pred_get_name()) {
                            // cout << "dependency found: (R" << i << ",R" << z << ")" << endl;
                            graph.addEdge(z,i);
                        }
                    }
                }
            }
            return graph;
        }

        Graph create_graph() {
            vector<Rule> rules = prog.get_rules();
            Graph graph = Interpreter::makeGraph(rules);
            return graph;
        }

        Graph create_reverse_graph() {
            vector<Rule> rules = prog.get_rules();
            Graph graph = Interpreter::makeReverseGraph(rules);
            return graph;
        }

        stack<Node*>& dfs(Node*& node, Graph& graph, stack<Node*>& topo) {
            node->visit();
            // cout << "checking after visiting: " << node.check_visited() << endl;
            // cout << "visited: " << node.toString() << endl;
            set<int> adjacents = node->get_adjacents();
            for (int adjacentID : adjacents) {
                Node& on_node = graph.get_nodes()[adjacentID];
                bool has_visited = on_node.check_visited();
                Node* on_node_ptr = &on_node;
                // cout << "has_visited: " << has_visited << endl;
                if (!has_visited) {dfs(on_node_ptr, graph, topo);}
            }
            topo.push(node);
            return topo;
        }

        stack<Node*> dfs_forest(Graph& graph) {
            map<int,Node>& nodes = graph.get_nodes();
            for (auto& pair : nodes) {
                pair.second.visit_reset();
            }
            int post_num = 1;
            stack<Node*> topo;
            for (auto& pair : nodes) {
                if (!pair.second.check_visited()) {
                    Node* node_ptr = &pair.second;
                    dfs(node_ptr, graph, topo);
                }
            }
            return topo;
        }

        vector<stack<Node*>> make_sccs(Graph& graph) {
            // cout << "Reverse Graph" << endl;
            Graph reverse_graph = create_reverse_graph();
            // cout << reverse_graph.toString() << endl << endl;
            stack<Node*> topo = dfs_forest(reverse_graph);
            stack<Node*> topo_unvisited;
            while (!topo.empty()) {
                topo.top()->visit_reset();
                // cout << "node " << topo.top()->get_index_num() << " reset: " << topo.top()->check_visited() << endl;
                Node* node_to_push = topo.top();
                topo_unvisited.push(node_to_push);
                topo.pop();
            }
            stack<Node*> original_topo;
            while (!topo_unvisited.empty()) {
                Node* node_to_push2 = &graph.get_nodes()[topo_unvisited.top()->get_index_num()];
                topo.push(node_to_push2);
                topo_unvisited.pop();
            }
            vector<stack<Node*>> sccs;
            // cout << "topo.size(): " << topo.size() << endl;
            while (!topo.empty()) {
                Node* on_node = topo.top();
                // cout << "check visited: " << on_node->check_visited() << endl;
                if (!on_node->check_visited()) {
                    stack<Node*> inter_stack;
                    stack<Node*> pushing_stack = dfs(on_node, graph, inter_stack);
                    stack<Node*> p_stack_copy = pushing_stack;
                    // cout << endl << "stack added: " << endl;
                    while(!p_stack_copy.empty()) {
                        // cout << "R" << p_stack_copy.top()->get_index_num() << endl;
                        p_stack_copy.pop();
                    }
                    sccs.push_back(pushing_stack);
                }
                topo.pop();
                // cout << "topo: " << topo.size() << endl;
            }
            vector<stack<Node*>> sccs_copy = sccs;
            // cout << endl << "sccs vector: " << endl;
            // cout << "sccs.size(): " << sccs_copy.size() << endl;
            for (int i=0; i<sccs_copy.size(); i++) {
                // cout << "scc " << i << ": " << endl;
                while (!sccs_copy[i].empty()) {
                    // cout << "R" << sccs_copy[i].top()->get_index_num() << endl;
                    sccs_copy[i].pop();
                }
            }
            return sccs;
        }
        

        void evaluate() {
            eval_schemes();
            eval_facts();
            cout << "Dependency Graph" << endl;
            Graph graph = create_graph();
            cout << graph.toString() << endl << endl;
            vector<stack<Node*>> sccs = make_sccs(graph);
            cout << "Rule Evaluation" << endl;
            eval_rules(sccs, graph);
            cout << endl << "Query Evaluation" << endl;
            eval_queries();
        }
};