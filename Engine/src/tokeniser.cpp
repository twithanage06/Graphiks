#include "tokeniser.hpp"
#include <cstdio> 
#include <string>
#include <stdexcept>
#include <vector>

using namespace std;

double stodCatcher(const string& text){
    size_t used = 0;
    double num;
    try {
        num = stod(text, &used);
        if (used < text.length()){
            throw runtime_error("Malformed number");
        }
    }
    catch (std::invalid_argument&){
        throw runtime_error("Expected a number but got text");
    }
    catch (std::out_of_range&){
        throw runtime_error("Number out of range");
    }
    return num;
}

vector<Token> tokenise(const string& expression){
    vector<Token> tokens;
    string current_num;
    char op;
    for (size_t i = 0; i < expression.length(); i++){
        char current_char = expression[i];
        if (expression.compare(i, 4, "root") == 0) {
            tokens.push_back({TokenType::Root});
            i += 3;
            continue;
        }
        bool operator_flag = false;
        switch (current_char){
            case '+':
                op = '+';
                operator_flag = true;
                break;
            case '-':
                op = '-';
                operator_flag = true;
                break;
            case '*':
                op = '*';
                operator_flag = true;
                break;
            case '/':
                op = '/';
                operator_flag = true;
                break;
            case '^':
                op = '^';
                operator_flag = true;
                break;
            case '(':
                op = '(';
                operator_flag = true;
                break;
            case ')':
                op = ')';
                operator_flag = true;
                break;
            case ',':
                op = ',';
                operator_flag = true;
                break;
        }
        if (current_char != ' ' && operator_flag == false){
            current_num = current_num + current_char;
        }
        else if (operator_flag) {

            if (!current_num.empty()) {
                tokens.push_back({TokenType::Number, stodCatcher(current_num)});
                current_num.clear();
            }

            switch (op) {
                case '+':
                    tokens.push_back({TokenType::Plus});
                    break;
                case '-':
                    tokens.push_back({TokenType::Subtract});
                    break;
                case '*':
                    tokens.push_back({TokenType::Multiply});
                    break;
                case '/':
                    tokens.push_back({TokenType::Divide});
                    break;
                case '^':
                    tokens.push_back({TokenType::Exponent});
                    break;
                case '(':
                    tokens.push_back({TokenType::LeftParam});
                    break;
                case ')':
                    tokens.push_back({TokenType::RightParam});
                    break;
                case ',':
                    tokens.push_back({TokenType::Comma});
                    break;
            }
        }
    }
    if (current_num.length() > 0){
        tokens.push_back({TokenType::Number, stodCatcher(current_num)});
        current_num.clear();
    }
    return tokens;

}

