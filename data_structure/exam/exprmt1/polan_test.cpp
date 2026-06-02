#include <fstream>
#include <iostream>
#include <stack>
#include <string>
#include <vector>
#include <cctype>
#include <map>
#include <cmath>

using namespace std;

int getPrecedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

bool isOperand(char c) {
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

int toPostfix(const string& expr, vector<string>& postfix) {
    stack<char> st;
    int len = expr.length();
    bool expectOperand = true;
    int bracketCount = 0;

    for (int i = 0; i < len; ++i) {
        char c = expr[i];
        if (c == ' ') continue;

        if (isOperand(c)) {
            string operandStr = "";
            while (i < len && isOperand(expr[i])) {
                operandStr += expr[i];
                i++;
            }
            i--;
            postfix.push_back(operandStr);
            expectOperand = false;
        } else if (c == '(') {
            st.push(c);
            expectOperand = true;
            bracketCount++;
        } else if (c == ')') {
                    if (expectOperand) return 1;
                    while (!st.empty() && st.top() != '(') {
                        postfix.push_back(string(1, st.top()));
                        st.pop();
                    }
                    if (st.empty()) return 1;
                    st.pop();
                    bracketCount--;
                    expectOperand = false;
                } else if (isOperator(c)) {
            if (expectOperand) {
                return 1;
            } else {
                while (!st.empty() && st.top() != '(' && getPrecedence(st.top()) >= getPrecedence(c)) {
                    postfix.push_back(string(1, st.top()));
                    st.pop();
                }
            }
            st.push(c);
            expectOperand = true;
        } else {
            return 1;
        }
    }

    if (expectOperand && !postfix.empty()) return 1;
    if (bracketCount != 0) return 1;

    while (!st.empty()) {
        if (st.top() == '(') return 1;
        postfix.push_back(string(1, st.top()));
        st.pop();
    }
    return 0;
}

int evaluateAt(const vector<string>& postfix, const map<string, int>& vars, int& result) {
    stack<int> st;

    for (const string& token : postfix) {
        if (token == "+" || token == "-" || token == "*" || token == "/") {
            if (st.size() < 2) return 1;
            int val2 = st.top(); st.pop();
            int val1 = st.top(); st.pop();

            if (token == "+") st.push(val1 + val2);
            else if (token == "-") st.push(val1 - val2);
            else if (token == "*") st.push(val1 * val2);
            else if (token == "/") {
                if (val2 == 0) return 2;
                st.push(val1 / val2);
            }
        } else {
            bool isNum = true;
            for(char c: token) if(!isdigit(c) && c!='-') isNum = false;
            if (token.empty() || token == "-" || (token[0] == '-' && token.length() > 1 && !isdigit(token[1]))) isNum = false;

            if (isNum) {
                st.push(stoi(token));
            } else {
                if (vars.count(token) == 0) return 1;
                st.push(vars.at(token));
            }
        }
    }

    if (st.size() != 1) return 1;
    result = st.top();
    return 0;
}

int evaluatePostfix(const vector<string>& postfix, string& finalResult) {
    stack<string> st;

    for (const string& token : postfix) {
        if (token == "+" || token == "-" || token == "*" || token == "/") {
            if (st.size() < 2) return 1;
            string val2 = st.top(); st.pop();
            string val1 = st.top(); st.pop();

            bool isVal1Num = true, isVal2Num = true;
            for(char c: val1) if(!isdigit(c) && c!='-') isVal1Num = false;
            for(char c: val2) if(!isdigit(c) && c!='-') isVal2Num = false;
            
            if (val1.empty() || val1 == "-" || (val1[0] == '-' && val1.length() > 1 && !isdigit(val1[1]))) isVal1Num = false;
            if (val2.empty() || val2 == "-" || (val2[0] == '-' && val2.length() > 1 && !isdigit(val2[1]))) isVal2Num = false;

            if (isVal1Num && isVal2Num) {
                int n1 = stoi(val1);
                int n2 = stoi(val2);
                int resNum = 0;
                if (token == "+") resNum = n1 + n2;
                else if (token == "-") resNum = n1 - n2;
                else if (token == "*") resNum = n1 * n2;
                else if (token == "/") {
                    if (n2 == 0) return 2;
                    resNum = n1 / n2;
                }
                st.push(to_string(resNum));
            } else {
                string res = "(" + val1 + token + val2 + ")";
                st.push(res);
            }
        } else {
            st.push(token);
        }
    }

    if (st.size() != 1) return 1;
    finalResult = st.top();
    return 0;
}

string removeOuterBrackets(string s) {
    while (s.length() >= 2 && s.front() == '(' && s.back() == ')') {
        int count = 0;
        bool valid = true;
        for (int i = 0; i < s.length() - 1; ++i) {
            if (s[i] == '(') count++;
            else if (s[i] == ')') count--;
            if (count == 0) { valid = false; break; }
        }
        if (valid) s = s.substr(1, s.length() - 2);
        else break;
    }
    return s;
}

int main() {
    ifstream fin("in.txt");
    ofstream fout("out.txt");

    if (!fin) {
        return 1;
    }

    int n;
    if (!(fin >> n)) return 0;
            string dummy;
            getline(fin, dummy);

    for (int i = 1; i <= n; ++i) {
        string expr1, expr2;
        getline(fin, expr1);
        getline(fin, expr2);

        vector<string> postfix1, postfix2;
        
        int status1 = toPostfix(expr1, postfix1);
        int status2 = toPostfix(expr2, postfix2);

        string errorMsg = "";
        if (status1 == 1) errorMsg += "表达式1无效！";
        if (status2 == 1) errorMsg += "表达式2无效！";

        if (!errorMsg.empty()) {
            fout << "测试用例" << i << "：" << errorMsg << endl;
            continue;
        }

        string result1, result2;
        int evalStatus1 = evaluatePostfix(postfix1, result1);
        int evalStatus2 = evaluatePostfix(postfix2, result2);

        errorMsg = "";
        if (evalStatus1 == 2) errorMsg += "表达式1除0出错！";
        if (evalStatus2 == 2) errorMsg += "表达式2除0出错！";

        if (!errorMsg.empty()) {
            fout << "测试用例" << i << "：" << errorMsg << endl;
            continue;
        }


        if (evalStatus1 == 1) errorMsg += "表达式1无效！";
        if (evalStatus2 == 1) errorMsg += "表达式2无效！";

        if (!errorMsg.empty()) {
            fout << "测试用例" << i << "：" << errorMsg << endl;
            continue;
        }
        
        cout << "Test " << i << ": " << removeOuterBrackets(result1) << " vs " << removeOuterBrackets(result2) << endl;


        string r1 = removeOuterBrackets(result1);
        string r2 = removeOuterBrackets(result2);

        if (r1 == r2) {
            fout << "测试用例" << i << "：TRUE" << endl;
        } else {
             bool equivalent = false;
             map<string, int> vars;

             for (const string& token : postfix1) {
                 bool isNum = true;
                 for(char c: token) if(!isdigit(c) && c!='-') isNum = false;
                 if (token.empty() || token == "-" || (token[0] == '-' && token.length() > 1 && !isdigit(token[1]))) isNum = false;
                 if (!isNum && token != "+" && token != "-" && token != "*" && token != "/") vars[token] = 0;
             }
             for (const string& token : postfix2) {
                 bool isNum = true;
                 for(char c: token) if(!isdigit(c) && c!='-') isNum = false;
                 if (token.empty() || token == "-" || (token[0] == '-' && token.length() > 1 && !isdigit(token[1]))) isNum = false;
                 if (!isNum && token != "+" && token != "-" && token != "*" && token != "/") vars[token] = 0;
             }

             int testVals[5][5] = {
                 {1, 2, 3, 4, 5},
                 {5, 4, 3, 2, 1},
                 {10, 20, 30, 40, 50},
                 {7, 11, 13, 17, 19},
                 {100, 200, 300, 400, 500}
             };

             for (int t = 0; t < 5; ++t) {
                 int varIdx = 0;
                 for (auto& pair : vars) {
                     pair.second = testVals[t][varIdx % 5];
                     varIdx++;
                 }

                 int res1 = 0, res2 = 0;
                 int ev1 = evaluateAt(postfix1, vars, res1);
                 int ev2 = evaluateAt(postfix2, vars, res2);

                 if (ev1 == 2 || ev2 == 2) {
                     string err = "";
                     if (ev1 == 2) err += "表达式1除0出错！";
                     if (ev2 == 2) err += "表达式2除0出错！";
                     fout << "测试用例" << i << "：" << err << endl;
                     goto next_test_case;
                 } else if (ev1 == 0 && ev2 == 0 && res1 == res2) {
                     equivalent = true;
                     break;
                 }
             }
             next_test_case:;

             if (equivalent) {
                 fout << "测试用例" << i << "：TRUE" << endl;
             } else {
                 fout << "测试用例" << i << "：FALSE" << endl;
             }
        }
    }

    fin.close();
    fout.close();
    return 0;
}