#include <bits/stdc++.h>
using namespace std;

struct State {
    int id;
    vector<pair<char,int>> transition;
    bool isFinal;
    State(int i=0): id(i), isFinal(false) {}
};

struct fragment {
    vector<State> states;
    int start, accept;
    fragment() : start(-1), accept(-1) {}
    fragment(const vector<State>& s, int st, int ac) : states(s), start(st), accept(ac) {}
};

vector<State> offset_states(const vector<State>& orig, int offset) {
    vector<State> res = orig;
    for (auto& st : res) {
        st.id += offset;
        for (auto& tr : st.transition) tr.second += offset;
    }
    return res;
}

fragment make_basic(char c) {
    vector<State> states;
    int s = (int)states.size();
    states.push_back(State(s));
    int a = (int)states.size();
    states.push_back(State(a));
    states[s].transition.push_back({c, a});
    states[a].isFinal = true;
    return fragment(states, s, a);
}

struct NFA {
    vector<State> states;
    int start, accept;
    NFA() {
        start = addState();
        accept = addState();
        states[accept].isFinal = true;
    }
    int addState() {
        states.push_back(State((int)states.size()));
        return (int)states.size()-1;
    }
    void addEdge(int u, int v, char c) {
        states[u].transition.push_back({c,v});
    }
};

bool isAlphabet(char c) {
    return c=='a'||c=='b'||c=='c';
}

// Returns true if c can be at the left of a concatenation
bool isConcatLeft(char c) {
    return isAlphabet(c) || c == ')' || c == '*';
}

// Returns true if c can be at the right of a concatenation
bool isConcatRight(char c) {
    return isAlphabet(c) || c == '(';
}

string addConcat(string input)
{
    string output = "";
    int l = input.length();
    for (int i = 0; i < l - 1; i++) {
        output += input[i];
        if (isConcatLeft(input[i]) && isConcatRight(input[i + 1])) {
            output += '.';
        }
    }
    if (l > 0) output += input[l - 1];
    return output;
}

int precedence(char op) {
    if (op == '*') return 3;
    if (op == '.') return 2;
    if (op == '+') return 1;
    return 0;
}

string infixToPostfix(string expr) {
    string output;
    stack<char> ops;
    for (char c : expr) {
        if (isAlphabet(c)) {
            output += c;
        } else if (c == '(') {
            ops.push(c);
        } else if (c == ')') {
            while (!ops.empty() && ops.top() != '(') {
                output += ops.top();
                ops.pop();
            }
            if (!ops.empty() && ops.top() == '(') ops.pop();
        } else if (c == '*' || c == '+' || c == '.') {
            while (!ops.empty() && precedence(ops.top()) >= precedence(c)) {
                output += ops.top();
                ops.pop();
            }
            ops.push(c);
        }
    }
    while (!ops.empty()) {
        output += ops.top();
        ops.pop();
    }
    return output;
}

NFA getNFA(string reg)
{
    string postfix = infixToPostfix(reg);
    cout << "Postfix: " << postfix << endl;

    vector<fragment> stack;
    for (char c : postfix) 
    {
        if (isAlphabet(c)) 
        {
            stack.push_back(make_basic(c));
        } 
        else if (c == '*') 
        {
            fragment frag = stack.back(); stack.pop_back();
            int s = 0;
            int offset = 1;
            int a = (int)frag.states.size() + 1;
            vector<State> states;
            states.push_back(State(s));
            auto frag_states = offset_states(frag.states, offset);
            states.insert(states.end(), frag_states.begin(), frag_states.end());
            states.push_back(State(a));
            states[a].isFinal = true;
            states[s].transition.push_back({'E', frag.start + offset});
            states[s].transition.push_back({'E', a});
            states[frag.accept + offset].transition.push_back({'E', frag.start + offset});
            states[frag.accept + offset].transition.push_back({'E', a});
            states[frag.accept + offset].isFinal = false;
            stack.push_back(fragment(states, s, a));
        } 
        else if (c == '.') 
        {
            fragment frag2 = stack.back(); stack.pop_back();
            fragment frag1 = stack.back(); stack.pop_back();
            int offset = (int)frag1.states.size();
            vector<State> states = frag1.states;
            auto frag2_states = offset_states(frag2.states, offset);
            states.insert(states.end(), frag2_states.begin(), frag2_states.end());
            states[frag1.accept].transition.push_back({'E', frag2.start + offset});
            states[frag1.accept].isFinal = false;
            states[frag2.accept + offset].isFinal = true;
            stack.push_back(fragment(states, frag1.start, frag2.accept + offset));
        } 
        else if (c == '+') 
        {
            fragment frag2 = stack.back(); stack.pop_back();
            fragment frag1 = stack.back(); stack.pop_back();
            int s = 0;
            int offset1 = 1;
            int offset2 = offset1 + (int)frag1.states.size();
            int a = offset2 + (int)frag2.states.size();
            vector<State> states;
            states.push_back(State(s));
            auto frag1_states = offset_states(frag1.states, offset1);
            auto frag2_states = offset_states(frag2.states, offset2);
            states.insert(states.end(), frag1_states.begin(), frag1_states.end());
            states.insert(states.end(), frag2_states.begin(), frag2_states.end());
            states.push_back(State(a));
            states[a].isFinal = true;
            states[s].transition.push_back({'E', frag1.start + offset1});
            states[s].transition.push_back({'E', frag2.start + offset2});
            states[frag1.accept + offset1].transition.push_back({'E', a});
            states[frag2.accept + offset2].transition.push_back({'E', a});
            states[frag1.accept + offset1].isFinal = false;
            states[frag2.accept + offset2].isFinal = false;
            stack.push_back(fragment(states, s, a));
        }
    }
    if (stack.empty()) 
        return NFA();
    fragment result = stack.back();
    NFA nfa;
    nfa.states = result.states;
    nfa.start = result.start;
    nfa.accept = result.accept;
    nfa.states[nfa.accept].isFinal = true;
    return nfa;
}

void printNFA(const NFA &nfa) {
    cout << "NFA States and Transitions:\n";
    for (const auto &state : nfa.states) {
        cout << "State " << state.id;
        if (state.id == nfa.start) cout << " (start)";
        if (state.isFinal) cout << " (final)";
        cout << ":";
        for (const auto &trans : state.transition) {
            cout << " "<<trans.first<<","<<trans.second;
        }
        cout<<endl;
    }
}

int main() {
    cout << "Regex to epsilon-NFA"<<endl;
    cout << "Symbols: {a, b, c}, Operations: {.(implicit), +, *, ()}"<<endl;
    cout << "Enter regex: ";
    string input;
    getline(cin, input);

    string reg=addConcat(input);

    NFA nfa = getNFA(reg);

    printNFA(nfa);
    return 0;
}
