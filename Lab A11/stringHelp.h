#include <bits/stdc++.h>
using namespace std;

int getLabel(const string &str)
{
    int label = 0;
    for (char ch : str)
    {
        if (ch == ':' || ch == '\n')
            break;
        if (ch >= '0' && ch <= '9')
        {
            label *= 10;
            label += ch - '0';
        }
    }
    return label;
}

int isLabel(const string &str)
{
    int l = str.length();
    if (l >= 2 && str[0] == 'L')
        return getLabel(str);
    return -1;
}

int hasGoto(const string &str)
{
    const string GT = "goto";
    int n = str.length(), m = GT.length();
    int i = 0, j = 0;
    while (i < n && j < m)
    {
        if (str[i] == GT[j])
            j++;
        else
            j = 0;
        i++;
    }
    if (j != m)
        return -1;
    return getLabel(str.substr(i));
}

bool startsWith(const string &str, const string &sub)
{
    int n = str.length();
    int m = sub.length();
    int ptr = 0;
    if (m > n)
        return false;
    while (ptr < n)
    {
        if (ptr == m)
            return true;
        if (str[ptr] != sub[ptr])
            return false;
        ptr++;
    }
    return false;
}

string getDestLabel(const string &str)
{
    int n = str.size();
    n--;
    while (n >= 0)
    {
        if (str[n] == 'L')
            return str.substr(n);
    }
    return "";
}

string trim(const string &str)
{
    size_t first = str.find_first_not_of(" \t");
    size_t last = str.find_last_not_of(" \t");
    if (first == string::npos)
        return "";
    return str.substr(first, (last - first + 1));
}

bool isNumber(const string &str)
{
    if (str.empty())
        return false;
    for (char c : str)
    {
        if (!isdigit(c) && c != '-')
            return false;
    }
    return true;
}

pair<string, string> splitAtEqual(const string &str)
{
    size_t pos = str.find('=');
    if (pos == string::npos)
        return {"", ""};
    return {trim(str.substr(0, pos)),
            trim(str.substr(pos + 1))};
}

vector<string> splitExpression(const string &expr)
{
    vector<string> tokens;
    string token;
    stringstream ss(expr);
    while (ss >> token)
    {
        tokens.push_back(token);
    }
    return tokens;
}

int evaluateConstant(const string &op, int a, int b)
{
    if (op == "+")
        return a + b;
    if (op == "-")
        return a - b;
    if (op == "*")
        return a * b;
    if (op == "/")
        return a / b;
    return 0;
}

string normalizeExpression(const vector<string>& tokens) {
    if(tokens.size() != 3)
        return "";
    
    string op = tokens[1];
    string a = tokens[0];
    string b = tokens[2];

    if(op == "+" || op == "*")
    {
        if(a > b) swap(a, b);
    }
    
    return a + " " + op + " " + b;
}

pair<bool,int> evaluateExpression(const vector<string>& tokens, const map<string,int>& constTable)
{
    if(tokens.size()==1)
    {
        if(isNumber(tokens[0]))
            return {true, stoi(tokens[0])};
        if(constTable.count(tokens[0]))
            return {true, constTable.at(tokens[0])};
        return {false, 0};
    }
    
    if(tokens.size()!=3)
        return {false, 0};
    
    int val1, val2;
    bool canEval = true;
    
    if(isNumber(tokens[0])) 
        val1 = stoi(tokens[0]);
    else if(constTable.count(tokens[0]))
        val1 = constTable.at(tokens[0]);
    else 
        canEval = false;
    
    if(isNumber(tokens[2]))
        val2 = stoi(tokens[2]);
    else if(constTable.count(tokens[2]))
        val2 = constTable.at(tokens[2]);
    else
        canEval = false;
        
    if(!canEval)
        return {false, 0};
    
    string op = tokens[1];
    if(op=="+" || op=="-" || op=="*" || op=="/")
        return {true, evaluateConstant(op,val1,val2)};
    else if(op==">")
        return {true, val1 > val2};
    else if(op=="<")
        return {true, val1 < val2};
    else if(op=="and")
        return {true, val1 && val2};
        
    return {false, 0};
}