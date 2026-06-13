#pragma once
#include "Token.h"
#include <vector>
using std::vector;
#include <stdexcept>
using std::runtime_error, std::exception;
#include <iostream>
using std::cout, std::endl, std::cerr;
#include <set>
using std::set;


// other data types


class Parameter {
    private:
        string par_name;
    public:
        Parameter(string par_name) : par_name(par_name) {}

        string par_to_string() {
            return par_name;
        }
};


class Predicate {
    private:
        string name;
        vector<Parameter> parameters;
    public:
        Predicate() : name() {}

        string predicate_to_string() {
            string out_string = name + "(";
            for (int i=0; i<parameters.size(); i++){
                out_string += parameters[i].par_to_string();
                if (i<parameters.size()-1){
                    out_string += ",";
                }
            }
            out_string += ")";
            return out_string;
        }
        void give_name(string g_name) {
            name = g_name;
        }
        void add_par(Parameter par) {
            parameters.push_back(par);
        }
        string pred_get_name() {
            return name;
        }
        vector<Parameter>& pred_get_parameters() {
            return parameters;
        }
        void print_predicate() {
            cout << name << ":" << endl;
            for (int i=0; i<parameters.size();i++) {
                cout << parameters[i].par_to_string() << endl;
            }
        }
};

class Rule {
    private:
        Predicate head;
        vector<Predicate> bodies;
    public:
        Rule() : head(), bodies() {}
        void add_body(Predicate body) {
            bodies.push_back(body);
        }
        string rule_to_string() {
            string rule_string = head.predicate_to_string() + " :- ";
            for (int i=0; i<bodies.size(); i++){
                rule_string += (bodies[i].predicate_to_string());
                if (i<bodies.size()-1) {
                    rule_string += ", ";
                }
            }
            rule_string += ".";
            return rule_string;
        }
        vector<Predicate>& get_rule_bodies() {
            return bodies;
        }
        Predicate& get_head(){
            return head;
        }
};


class DatalogProgram {
    private: 
        vector<Predicate> schemes;
        vector<Predicate> facts;
        vector<Predicate> queries;
        vector<Rule> rules;
        set<string> domain;
    public:
        DatalogProgram() : schemes(), facts(), queries(), rules() {}
        void add_scheme (Predicate scheme) {
            schemes.push_back(scheme);
        }
        void add_fact (Predicate fact) {
            facts.push_back(fact);
        }
        void add_query(Predicate query) {
            queries.push_back(query);
        }
        void add_rule(Rule rule) {
            rules.push_back(rule);
        }
        void add_domain(string dom) {
            domain.insert(dom);
        }
        vector<Predicate>& get_schemes() {
            return schemes;
        }
        vector<Predicate>& get_queries() {
            return queries;
        }
        vector<Rule>& get_rules() {
            return rules;
        }
        vector<Predicate>& get_facts() {
            return facts;
        }
        void datalogProgram_print() {
            // schemes print
            cout << "Schemes(" << schemes.size() << "):" << endl;
            for(int i=0; i<schemes.size(); i++) {
                cout << "  " << schemes[i].pred_get_name() << "(";
                for (int j=0; j<schemes[i].pred_get_parameters().size(); j++){
                    cout << schemes[i].pred_get_parameters()[j].par_to_string();
                    if((j+1)!=schemes[i].pred_get_parameters().size()) {cout << ",";}
                }
                cout << ")" << endl;
            }
            // facts print
            cout << "Facts(" << facts.size() << "):" << endl;
            for(int i=0; i<facts.size(); i++) {
                cout << "  " << facts[i].pred_get_name() << "(";
                for (int j=0; j<facts[i].pred_get_parameters().size(); j++){
                    cout << facts[i].pred_get_parameters()[j].par_to_string();
                    if((j+1)!=facts[i].pred_get_parameters().size()) {cout << ",";}
                }
                cout << ")." << endl;
            }
            // rules print
            cout << "Rules(" << rules.size() << "):" << endl;
            for(int i=0; i<rules.size(); i++) {
                cout << "  " << rules[i].get_head().pred_get_name() << "(";
                for (int j=0; j<rules[i].get_head().pred_get_parameters().size(); j++){
                    cout << rules[i].get_head().pred_get_parameters()[j].par_to_string();
                    if (j+1!=rules[i].get_head().pred_get_parameters().size()) {cout << ",";}
                }
                cout << ") :- ";
                for (int j=0; j<rules[i].get_rule_bodies().size();j++){
                    cout << rules[i].get_rule_bodies()[j].pred_get_name() << "(";
                    for (int z=0; z<rules[i].get_rule_bodies()[j].pred_get_parameters().size(); z++){
                        cout << rules[i].get_rule_bodies()[j].pred_get_parameters()[z].par_to_string();
                        if (z+1!=rules[i].get_rule_bodies()[j].pred_get_parameters().size()) {cout << ",";}
                    }
                    cout << ")";
                    if (j+1!=rules[i].get_rule_bodies().size()) {cout << ",";}
                }
                cout << "." << endl;
            }
            //queries print
            cout << "Queries(" << queries.size() << "):" << endl;
            for(int i=0; i<queries.size(); i++) {
                cout << "  " << queries[i].pred_get_name() << "(";
                for (int j=0; j<queries[i].pred_get_parameters().size(); j++){
                    cout << queries[i].pred_get_parameters()[j].par_to_string();
                    if((j+1)!=queries[i].pred_get_parameters().size()) {cout << ",";}
                }
                cout << ")?" << endl;
            }
            // domain print
            cout << "Domain(" << domain.size() << "):" << endl;
            for (string i : domain){
                cout << "  " << i << endl;
            }
        }
};


class Parser {

    private:
        vector<Token> tokens;
        int index;
        DatalogProgram data;
    
    public:
        Parser(const vector<Token>& tokens) : tokens(tokens), index(0), data() {}
        
        TokenType tokenType() const {
            return tokens[index].get_type();
        }
        string get_token_val() const {
            return tokens[index].get_value();
        }
        string token_string() {
            return tokens[index].toString();
        }
        void advanceToken() {
            index++;
        }
        void throwError() {
            cout << endl;
            throw runtime_error("Failure!");
            cout << "token: " << tokens[index].toString() << endl; 
            cout << endl;
            throw runtime_error("Failure!");
        }
        void match(TokenType t) {
            // cout << "match: " << tokens[index].toString() << endl;
            if (tokens[index].get_type() == t) {
                // cout << "matched" << endl;
                advanceToken();
            }
            else {throw tokens[index];}
        }

        // Parsing functions:

        // parameter -> STRING | ID
        void parameter(Predicate& pred) {
            // cout << "called parameter" << endl;
            if (tokenType() == STRING) {
                pred.add_par(get_token_val());
                // data.add_domain(get_token_val());
                // cout << "added string: " << tokens[index].toString() << endl;
                match(STRING);
            }
            else {
                pred.add_par(get_token_val());
                // cout << "added id: " << tokens[index].toString() << endl;
                match(ID);
            }
        }
        // parameterList -> COMMA parameter parameterList | lambda
        void parameterList(Predicate& pred) {
            // cout << "called parameterList" << endl;
            if (tokenType() == COMMA) {
                match(COMMA);
                parameter(pred);
                parameterList(pred);
            }
            else {
                //lambda
            }
        }
        // idList -> COMMA ID idList | lambda
        void idList(Predicate& pred) {
            // cout << "called idList" << endl;
            if (tokenType() == COMMA) {
                match(COMMA);
                pred.add_par(get_token_val());
                match(ID);
                idList(pred);
            }
            else {
                //lambda :)
            }
        }
        // stringList -> COMMA STRING stringList | lambda
        void stringList(Predicate& pred) {
            // cout << "called stringList" << endl;
            if (tokenType() == COMMA) {
                match(COMMA);
                pred.add_par(get_token_val());
                data.add_domain(get_token_val());
                match(STRING);
                stringList(pred);
            }
            else {
                //lambda
            }
        }
        // headPredicate -> ID LEFT_PAREN ID idList RIGHT_PAREN
        void headPredicate(Predicate& pred) {
            // cout << "called headPredicate" << endl;
            pred.give_name(get_token_val());
            match(ID);
            match(LEFT_PAREN);
            pred.add_par(get_token_val());
            match(ID);
            idList(pred);
            match(RIGHT_PAREN);
        }
        //predicate -> ID LEFT_PAREN parameter parameterList RIGHT_PAREN
        void predicate(vector<Predicate>& vec) {
            Predicate pred;
            // cout << "called predicate" << endl;
            pred.give_name(get_token_val());
            match(ID);
            match(LEFT_PAREN);
            parameter(pred);
            parameterList(pred);
            match(RIGHT_PAREN);
            vec.push_back(pred);
        }
        // predicateList -> COMMA predicate predicateList | lambda
        void predicateList(vector<Predicate>& vec) {
            // cout << "called predicateList" << endl;
            if (tokenType() == COMMA) {
                match(COMMA);
                predicate(vec);
                predicateList(vec);
            }
            else {
                //lambda
            }
        }
        // scheme -> ID LEFT_PAREN ID idList RIGHT_PAREN
        void scheme() {
            Predicate scheme1;
            // cout << "called scheme" << endl;
            scheme1.give_name(get_token_val());
            match(ID);
            match(LEFT_PAREN);
            scheme1.add_par(get_token_val());
            match(ID);
            idList(scheme1);
            match(RIGHT_PAREN);
            data.add_scheme(scheme1);
        }
        // fact -> ID LEFT_PAREN STRING stringList RIGHT_PAREN PERIOD
        void fact() {
            Predicate fact1;
            // cout << "called fact" << endl;
            fact1.give_name(get_token_val());
            match(ID);
            match(LEFT_PAREN);
            fact1.add_par(get_token_val());
            data.add_domain(get_token_val());
            match(STRING);
            stringList(fact1);
            match(RIGHT_PAREN);
            match(PERIOD);
            data.add_fact(fact1);
        }
        // rule -> headPredicate COLON_DASH predicate predicateList PERIOD
        void rule() {
            Rule rl;
            // cout << "called rule" << endl;
            headPredicate(rl.get_head());
            match(COLON_DASH);
            Predicate pred1;
            predicate(rl.get_rule_bodies());
            predicateList(rl.get_rule_bodies());
            match(PERIOD);
            data.add_rule(rl);
        }
        // query -> predicate Q_MARK
        void query() {
            // cout << "called query" << endl;
            predicate(data.get_queries());
            match(Q_MARK);
        }
        // schemelist -> scheme schemeList | lambda
        void schemeList() {
            // cout << "called schemeList" << endl;
            if (tokenType() == ID) {
                scheme();
                schemeList();
            }
            else {
                // lambda
            }
        }
        // factList -> fact factList | lambda
        void factList() {
            // cout << "called factList" << endl;
            if (tokenType() == ID) {
                fact();
                factList();
            }
        }
        // ruleList -> rule ruleList | lambda
        void ruleList() {
            // cout << "called ruleList" << endl;
            if (tokenType() == ID){
                rule();
                ruleList();
            }
            else {
                //lamda
            }
        }
        // queryList -> query queryList | lambda
        void queryList() {
            // cout << "called queryList" << endl;
            if (tokenType() == ID) {
                query();
                queryList();
            }
            else {
                // lambda
            }
        }
        // scheme
        void scheme_parse() {
            // cout << "called scheme_parse" << endl; 
            match(SCHEMES);
            match(COLON);
            scheme();
            // cout << "scheme1: " << scheme1.predicate_to_string() << endl;
            schemeList();
            //data.add_scheme(schemes);
        }
        // fact
        void fact_parse() {
            // cout << "called fact parse" << endl;
            match(FACTS);
            match(COLON);
            factList();
        }
        // rule
        void rule_parse() {
            // cout << "called rule_parse" << endl;
            match(RULES);
            match(COLON);
            ruleList();
        }
        // query
        void query_parse() {
            // cout << "called query_parse" << endl;
            match(QUERIES);
            match(COLON);
            query();
            queryList();
        }

        // overall parse function
        DatalogProgram parse() {
            try {
                scheme_parse();
                fact_parse();
                rule_parse();
                query_parse();
                match(END);
                // cout << "Success!" << endl;
                // data.datalogProgram_print();
                return data;
            }
            catch (const Token& t) {
                cout << "Failure!" << endl;
                cout << "  " << t.toString() << endl;
                return data;
            }
        }
};