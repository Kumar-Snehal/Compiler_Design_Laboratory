#include <bits/stdc++.h>
using namespace std;

vector<char> NT, T;
vector<vector<string>> trans;
vector<vector<char>> firstSet, followSet;
vector<vector<int>> parseTable;

string trim(string& s)
{
    size_t start = s.find_first_not_of(" \t\r\n");
    size_t end = s.find_last_not_of(" \t\r\n");
    if (start == string::npos) 
        return "";
    return s.substr(start, end - start + 1);
}

int readInputFiles()
{
    ifstream fin("GrammarLL.txt");
    if (!fin)
    {
        cerr << "Error opening file.\n";
        return -1;
    }

    string line;

    if (getline(fin, line))
    {
        istringstream iss(line);
        char nt;
        while (iss >> nt)
            NT.push_back(nt);
    }

    if (getline(fin, line))
    {
        istringstream iss(line);
        char t;
        while (iss >> t)
            T.push_back(t);
    }

    trans.resize(NT.size());

    while (getline(fin, line))
    {
        if (line.empty()) 
            continue;
        size_t dash = line.find('-');
        if (dash == string::npos)
            continue;
        char lhs = line[0];
        string rhs = line.substr(dash + 2);
        vector<string> prods;
        istringstream iss(rhs);
        string prod;
        while (getline(iss, prod, '|'))
        {
            prods.push_back(trim(prod));
        }
        auto it = find(NT.begin(), NT.end(), lhs);
        if (it != NT.end()) {
            int idx = distance(NT.begin(), it);
            trans[idx] = prods;
        }
    }

    ifstream ff("First-Follow.txt");
    if (!ff)
    {
        cerr << "Error opening file.\n";
        return -1;
    }

    firstSet.resize(NT.size());
    followSet.resize(NT.size());

    int ntIdx = 0;
    while (getline(ff, line))
    {
        if (line.empty())
            continue;
        char nt = line[0];
        string first, follow;
        if (getline(ff, first) && getline(ff, follow))
        {
            istringstream iss1(first), iss2(follow);
            char sym;
            vector<char> firstArr, followArr;
            while (iss1 >> sym)
                firstArr.push_back(sym);
            while (iss2 >> sym)
                followArr.push_back(sym);
            auto it = find(NT.begin(), NT.end(), nt);
            if (it != NT.end()) {
                int idx = distance(NT.begin(), it);
                firstSet[idx] = firstArr;
                followSet[idx] = followArr;
            }
        }
    }
    return 0;
}

vector<char> getFirst(string prod)
{
    vector<char> result;
    if (prod=="e")
    {
        result.push_back('e');
        return result;
    }
    for(char c:prod)
    {
        auto t=find(T.begin(),T.end(),c);
        if(t!=T.end())
        {
            result.push_back(c);
            return result;
        }
        auto nt=find(NT.begin(),NT.end(),c);
        if(nt!=NT.end())
        {
            int idx=distance(NT.begin(),nt);
            for(char ch:firstSet[idx])
            {
                if (ch!='e')
                    result.push_back(ch);
            }
            if(find(firstSet[idx].begin(),firstSet[idx].end(),'e')==firstSet[idx].end())
                return result;
        }
        else
        {
            return result;
        }
    }
    result.push_back('e');
    return result;
}

void buildParseTable()
{
    parseTable.resize(NT.size(), vector<int>(T.size(), -1));
    for(int i=0;i<NT.size();i++)
    {
        for(int j=0;j<trans[i].size();j++)
        {
            string prod=trans[i][j];
            vector<char> firsts=getFirst(prod);
            bool hasEpsilon=false;
            for(char ch:firsts)
            {
                if(ch=='e')
                {
                    hasEpsilon=true;
                    continue;
                }
                int t=find(T.begin(),T.end(),ch)-T.begin();
                if(t!=T.size())
                {
                    parseTable[i][t]=j;
                }
            }
            if(hasEpsilon)
            {
                for(char ch:followSet[i])
                {
                    int t=find(T.begin(),T.end(),ch)-T.begin();
                    if(t!=T.size())
                    {
                        parseTable[i][t]=j;
                    }
                }
            }
        }
    }
}

void printParseTable()
{
    cout<<"\nParse Table:\n";
    cout<<"    ";
    for(char t:T)
        cout<<t<<" ";
    cout<<endl;
    for(int i=0;i<NT.size();i++)
    {
        cout<<NT[i]<<" | ";
        for(int j=0;j<T.size();j++)
        {
            if(parseTable[i][j]==-1)
                cout<<"  ";
            else
                cout<<parseTable[i][j]<<" ";
        }
        cout<<endl;
    }
}

void printStep(stack<char> st,string curr,int p)
{
    static int step=1;
    cout<<step++<<":"<<endl;
    stack<char> dup;
    while(!st.empty())
    {
        dup.push(st.top());
        st.pop();
    }
    cout<<"Stack: ";
    while(!dup.empty())
    {
        cout<<dup.top();
        dup.pop();
    }
    cout<<endl;
    cout<<"Matched: ";
    for(int i=0;i<p;i++)
        cout<<curr[i];
    cout<<endl;
    cout<<"Remaining Input: ";
    for(int i=p;i<curr.length();i++)
        cout<<curr[i];
    cout<<endl;
    cout<<endl;
}

bool parseInput(string &input)
{
    string current=input;
    if(current.back()!='$')
        current+='$';
    stack<char> st;
    st.push('$');
    st.push(NT[0]);
    int progress=0;
    while(!st.empty())
    {
        printStep(st,current,progress);
        if(st.top()==current[progress])
        {
            cout<<"Match "<<st.top()<<endl;
            st.pop();
            progress++;
        }
        else
        {
            char top=st.top();
            st.pop();
            char currSym=current[progress];
            auto nt=find(NT.begin(),NT.end(),top);
            if(nt==NT.end())
                return false;
            int ntIdx=distance(NT.begin(),nt);
            auto t=find(T.begin(),T.end(),currSym);
            if(t==T.end())
                return false;
            int tIdx=distance(T.begin(),t);
            int prodIdx=parseTable[ntIdx][tIdx];
            if(prodIdx==-1)
                return false;
            string prod=trans[ntIdx][prodIdx];
            for(int i=prod.length()-1;i>=0;i--)
                if(prod[i]!='e')
                    st.push(prod[i]);
        }
    }
    printStep(st,current,progress);
    if(progress!=current.length())
        return false;
    return true;
}

int main()
{
    if(readInputFiles())
    {
        return 0;
    }

    cout<<"Grammar:"<<endl;
    cout<<"Non Terminals:";
    for(auto &nt:NT)
        cout<<nt<<" ";
    cout<<endl;
    cout<<"Terminals:";
    for(auto &t:T)
        cout<<t<<" ";
    cout<<endl;
    cout<<"Transitions:"<<endl;
    for(size_t i=0; i<NT.size(); i++)
    {
        cout<<NT[i]<<" -> ";
        for(size_t j=0; j<trans[i].size(); j++)
        {
            if(j>0)
                cout<<" | ";
            cout<<trans[i][j];
        }
        cout<<endl;
    }
    cout<<"\nFirst and Follow Sets:"<<endl;
    for(size_t i=0; i<NT.size(); i++)
    {
        cout<<"\nNon Terminal: "<<NT[i]<<endl;
        cout<<"First:";
        for (auto &c : firstSet[i])
            cout<<" "<<c;
        cout<<endl;
        cout<<"Follow:";
        for (auto &c : followSet[i])
            cout<<" "<<c;
        cout<<endl;
    }

    buildParseTable();
    printParseTable();
    cout<<endl;
    cout<<"Enter input string to parse: ";
    string input;
    cin>>input;
    if(parseInput(input))
        cout<<"Accepted"<<endl;
    else
        cout<<"Rejected"<<endl;
    return 0;
}