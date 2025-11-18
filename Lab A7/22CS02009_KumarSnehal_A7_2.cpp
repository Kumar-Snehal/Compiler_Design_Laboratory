#include <bits/stdc++.h>
#include <iomanip>
using namespace std;

vector<char> NT, T;
vector<pair<char, vector<char>>> productions;
vector<vector<int>> NTProdMap;

int readInputFiles()
{
    ifstream fin("Grammar.txt");
    if (!fin)
    {
        cerr << "Error opening file.\n";
        return -1;
    }

    string line;

    getline(fin, line);
    stringstream ss1(line);
    char nt;
    while (ss1 >> nt)
    {
        NT.push_back(nt);
    }

    getline(fin, line);
    stringstream ss2(line);
    char t;
    while (ss2 >> t)
    {
        T.push_back(t);
    }

    getline(fin, line);

    NTProdMap.resize(NT.size());

    while (getline(fin, line))
    {
        if (line.empty())
            continue;
        stringstream ss(line);
        char lhs;
        ss >> lhs;
        vector<char> rhs;
        char symbol;
        while (ss >> symbol)
        {
            rhs.push_back(symbol);
        }
        productions.push_back({lhs, rhs});
        auto it = find(NT.begin(), NT.end(), lhs);
        if (it != NT.end())
        {
            int idx = distance(NT.begin(), it);
            NTProdMap[idx].push_back(productions.size() - 1);
        }
    }

    fin.close();
    // Print for debugging
    cout << "Productions:\n";
    for (size_t i = 0; i < productions.size(); ++i)
    {
        cout << i << ": " << productions[i].first << " -> ";
        for (char c : productions[i].second)
            cout << c << " ";
        cout << "\n";
    }
    cout << "Non-terminal to production mapping:\n";
    for (size_t i = 0; i < NTProdMap.size(); ++i)
    {
        cout << NT[i] << ": ";
        for (int idx : NTProdMap[i])
            cout << idx << " ";
        cout << "\n";
    }
    return 0;
}

class Automaton
{
    // Item = {production number, dot position}
    using Item = pair<int, int>;
    using State = set<Item>;

public:
    vector<State> states;
    map<int, map<char, int>> transitions;
    const int acceptState = -1;

    State closure(State &st)
    {
        State result = st;
        bool changed = true;
        // keep going on till new productions cannot be added
        while (changed)
        {
            changed = false;
            State newItems;
            // for each prodoction in state
            for (auto item : result)
            {
                int prodIdx = item.first;
                int dotPos = item.second;
                if (dotPos >= productions[prodIdx].second.size())
                    continue;
                // check what character is next to the dot marker
                char symbol = productions[prodIdx].second[dotPos];
                auto it = find(NT.begin(), NT.end(), symbol);
                // if it is a Non-Terminal, add its productions with dot marker set to 0
                if (it != NT.end())
                {
                    int ntIdx = distance(NT.begin(), it);
                    for (int pIdx : NTProdMap[ntIdx])
                    {
                        Item newItem = {pIdx, 0};
                        if (result.find(newItem) != result.end())
                            continue;
                        newItems.insert(newItem);
                        changed = true;
                    }
                }
            }
            result.insert(newItems.begin(), newItems.end());
        }
        return result;
    }

    int addState(map<State, int> &stateIdMap, State &st, int &newStateId)
    {
        if (stateIdMap.find(st) == stateIdMap.end())
        {
            stateIdMap[st] = newStateId++;
            states.push_back(st);
        }
        return stateIdMap[st];
    }

    void Build()
    {
        map<State, int> stateIdMap;
        int newStateId = 0;

        State initialState = {{0, 0}};
        State startClosure = closure(initialState);
        int startId = addState(stateIdMap, startClosure, newStateId);

        queue<int> stateQueue;
        stateQueue.push(startId);

        while (!stateQueue.empty())
        {
            int currStateId = stateQueue.front();
            stateQueue.pop();
            State currState = states[currStateId];

            // for each T/NT track which all productions will advance
            map<char, State> symbolItems;
            for (auto item : currState)
            {
                int prodIdx = item.first;
                int dotPos = item.second;
                if (dotPos < productions[prodIdx].second.size())
                {
                    char symbol = productions[prodIdx].second[dotPos];
                    Item advanced = {prodIdx, dotPos + 1};
                    symbolItems[symbol].insert(advanced);
                }
            }

            // for each advancement of dot marker get the next state, and add to transitions
            for (auto &[symbol, items] : symbolItems)
            {
                if (symbol == '$')
                {
                    transitions[currStateId]['$'] = acceptState; // -1
                    continue;
                }
                State newState = closure(items);
                int nextStateId = addState(stateIdMap, newState, newStateId);
                if (transitions[currStateId].find(symbol) == transitions[currStateId].end())
                    stateQueue.push(nextStateId);
                transitions[currStateId][symbol] = nextStateId;
            }
        }
    }

    void Print()
    {
        cout << "LR(0) States and transitions:" << endl;
        for (int i = 0; i < states.size(); ++i)
        {
            cout << "State " << i << ":" << endl;
            for (auto item : states[i])
            {
                int prodIdx = item.first;
                int dotPos = item.second;
                cout << "  " << productions[prodIdx].first << " -> ";
                for (int k = 0; k <= productions[prodIdx].second.size(); ++k)
                {
                    if (k == dotPos)
                        cout << ". ";
                    if (k < productions[prodIdx].second.size())
                        cout << productions[prodIdx].second[k] << " ";
                }
                cout << "\n";
            }
            if (transitions[i].size() == 0)
                continue;
            cout << " Transitions:" << endl;
            for (auto &[symbol, toState] : transitions[i])
            {
                if (toState == -1)
                    cout << "  " << symbol << " -> acc" << endl;
                else
                    cout << "  " << symbol << " -> " << toState << endl;
            }
        }
    }
};

class ParseTable
{
public:
    // action[state_index][terminal_index]
    vector<vector<string>> Action;
    // goto[state_index][nonterminal_index]
    vector<vector<int>> GoTo;

    void Build(Automaton &automaton)
    {
        int numStates = automaton.states.size();
        Action.assign(numStates, vector<string>(T.size() + 1, "")); // +1 for $
        GoTo.assign(numStates, vector<int>(NT.size(), -1));

        for (int stateId = 0; stateId < numStates; stateId++)
        {
            const auto &state = automaton.states[stateId];

            // Reduce
            bool reducedOnce = false;
            for (auto item : state)
            {
                int prodIdx = item.first;
                int dotPos = item.second;
                if (dotPos == productions[prodIdx].second.size())
                {
                    if (reducedOnce)
                    {
                        cout << "\nReduce-Reduce Conflict in state " << stateId << endl;
                    }
                    reducedOnce = true;
                    for (int ti = 0; ti < T.size(); ti++)
                        Action[stateId][ti] = "R" + to_string(prodIdx);
                    Action[stateId][T.size()] = "R" + to_string(prodIdx); // '$' column
                }
                else if (reducedOnce)
                {
                    cout << "\nShift-Reduce Conflict in state " << stateId << endl;
                }
            }
            // Shift and GoTo
            bool shiftedOnce = false;
            for (auto &[symbol, nextState] : automaton.transitions[stateId])
            {
                auto tIt = find(T.begin(), T.end(), symbol);
                if (tIt != T.end())
                {
                    int ti = distance(T.begin(), tIt);
                    Action[stateId][ti] = "S" + to_string(nextState);
                    shiftedOnce = true;
                }
                else if (symbol == '$')
                {
                    int ti = T.size();
                    Action[stateId][ti] = "acc";
                    shiftedOnce = true;
                }
                else
                {
                    auto ntIt = find(NT.begin(), NT.end(), symbol);
                    if (ntIt != NT.end())
                    {
                        int nti = distance(NT.begin(), ntIt);
                        GoTo[stateId][nti] = nextState;
                        shiftedOnce = true;
                    }
                }
                if (reducedOnce && shiftedOnce)
                    cout << "\nShift-Reduce Conflict in state " << stateId << endl;
            }
        }
    }

    void Print()
    {
        cout << "\nLR(0) Parse Table:" << endl;

        const int colWidth = 5;

        cout << setw(colWidth) << left << "State";
        cout << " | " << setw(colWidth * (T.size() + 1) / 2) << left << ""
             << setw(colWidth * ((T.size() + 1) - (T.size() + 1) / 2)) << left << "Action";
        cout << " | " << setw(colWidth * (NT.size() / 2)) << left << ""
             << setw(colWidth * (NT.size() - NT.size() / 2)) << left << "Go To" << endl;

        cout << setw(colWidth) << left << "";
        cout << setw(colWidth) << left << " | ";
        for (char t : T)
            cout << setw(colWidth) << left << t;
        cout << setw(colWidth) << left << "$   | ";
        for (char nt : NT)
            cout << setw(colWidth) << left << nt;
        cout << endl;

        cout << string(colWidth * (3 + T.size() + NT.size()), '-') << "\n";

        for (int i = 0; i < Action.size(); ++i)
        {
            cout << setw(colWidth) << left << i << " | ";
            for (int ti = 0; ti < T.size(); ++ti)
                cout << setw(colWidth) << left << Action[i][ti];
            cout << setw(colWidth) << left << Action[i][T.size()] << " | ";
            for (int nti = 0; nti < NT.size(); ++nti)
            {
                if (GoTo[i][nti] == -1)
                    cout << setw(colWidth) << left << "";
                else
                    cout << setw(colWidth) << left << GoTo[i][nti];
            }
            cout << endl;
        }
    }
};

void printParsingHeader(const int colWidth)
{
    cout << setw(colWidth) << "Line";
    cout << setw(colWidth) << "Stack";
    cout << setw(colWidth) << "Symbols";
    cout << setw(colWidth) << "Input";
    cout << setw(colWidth) << "Action";
    cout << endl;
}

void printStep(const int colWidth, stack<int> st, stack<char> sym, stack<char> inp, string action)
{
    static int stepNo = 1;
    static int inputSize = inp.size();
    string stak = "";
    while (!st.empty())
    {
        stak += to_string(st.top());
        stak.push_back(' ');
        st.pop();
    }
    stak.pop_back();
    reverse(stak.begin(), stak.end());
    string symbols = "";
    while (!sym.empty())
    {
        symbols.push_back(sym.top());
        sym.pop();
    }
    reverse(symbols.begin(), symbols.end());
    string input = "";
    while (!inp.empty())
    {
        input.push_back(inp.top());
        inp.pop();
    }
    cout << setw(colWidth) << left << stepNo;
    cout << setw(colWidth) << left << stak;
    cout << setw(colWidth) << left << symbols;
    cout << setw(inputSize) << right << input << setw(colWidth - inputSize) << "";
    cout << setw(colWidth) << left << action;
    cout << endl;
    stepNo += 1;
}

int getNTIndex(char ch)
{
    for (int i = 0; i < NT.size(); i++)
    {
        if (ch == NT[i])
            return i;
    }
    return -1;
}

int getTIndex(char ch)
{
    if (ch == '$')
        return T.size();
    for (int i = 0; i < T.size(); i++)
    {
        if (ch == T[i])
            return i;
    }
    return -1;
}

bool parseInput(ParseTable &parseTable, string &input)
{
    int l = input.length();
    if (input[l - 1] != '$')
    {
        input.push_back('$');
        l++;
    }
    stack<int> st;
    stack<char> sym;
    stack<char> inp;
    st.push(0);
    sym.push('$');
    for (int i = l - 1; i >= 0; i--)
    {
        inp.push(input[i]);
    }
    const int colWidth = max(l, 20);
    printParsingHeader(colWidth);
    while (!inp.empty())
    {
        char ch = inp.top();
        int state = st.top();
        int idx = getTIndex(ch);
        if (idx == -1)
            return false;

        string action = parseTable.Action[state][idx];
        if (action == "") // No Action
            return false;
        if (action == "acc") // Accept
            break;
        if (action[0] == 'S') // Shift
        {
            int nextState = stoi(action.substr(1));
            sym.push(inp.top());
            inp.pop();
            st.push(nextState);
        }
        else // Reduce
        {
            int prodId = stoi(action.substr(1));
            vector<char> &toPop = productions[prodId].second;
            int popIdx = toPop.size();
            while (popIdx > 0)
            {
                popIdx -= 1;
                if (sym.top() != toPop[popIdx])
                    return false;
                sym.pop();
                st.pop();
            }
            sym.push(productions[prodId].first);
            st.push(parseTable.GoTo[st.top()][getNTIndex(sym.top())]);
        }
        printStep(colWidth, st, sym, inp, action);
    }
    printStep(colWidth, st, sym, inp, "acc");
    return true;
}

int main()
{
    if (readInputFiles())
    {
        return -1;
    }
    Automaton automaton;
    automaton.Build();
    automaton.Print();
    ParseTable parseTable;
    parseTable.Build(automaton);
    parseTable.Print();
    string input;
    cout << "\nEnter Input String to test: ";
    getline(cin, input);
    bool accepted = parseInput(parseTable, input);
    if (accepted)
        cout << "Input Accepted by Grammar" << endl;
    else
        cout << "Input Not Accepted by Grammar" << endl;
    return 0;
}