#include <bits/stdc++.h>
#include "stringHelp.h"
using namespace std;

#define VS vector<string>
#define VI vector<int>
#define VII vector<VI>

struct FlowGraph {
    VII basicBlocks;
    VII CFG;
};

int readFiles(VS &IC)
{
    IC.assign({});
    ifstream fin("IntermediateCode.txt");
    if (!fin)
    {
        cerr << "Error opening file.\n";
        return -1;
    }
    string line;
    while(getline (fin,line))
    {
        if(!line.empty())
            IC.push_back(line);
    }
    fin.close();
    return 0;
}

void printIC(const VS &IC)
{
    cout<<"===Intermediate Code==="<<endl;
    int lineNo=0;
    for(string s:IC)
        cout<<lineNo++<<". "<<s<<endl;
    cout<<"===\tEnd\t==="<<endl;
}

class Part1
{
    public:
    void printIO(const VII &in,const VII &out)
    {
        int n=in.size();
        for(int i=0;i<n;i++)
        {
            cout<<i<<":";
            for(int j:in[i])
                cout<<" "<<j;
            cout<<" |";
            for(int j:out[i])
                cout<<" "<<j;
            cout<<endl;
        }
    }

    void printVec(const VI &vec)
    {
        for(int i:vec)
            cout<<" "<<i;
        cout<<endl;
    }

    void printFG(const FlowGraph &fg)
    {
        int n=fg.basicBlocks.size();
        cout<<"\n===Basic Blocks==="<<endl;
        for(int i=0;i<n;i++)
        {
            cout<<"Block "<<i<<":";
            printVec(fg.basicBlocks[i]);
        }
        cout<<"===Control Flow Graph==="<<endl;
        for(int i=0;i<n;i++)
        {
            cout<<i<<":";
            printVec(fg.CFG[i]);
        }
        cout<<"===\tEnd\t==="<<endl;
    }

    FlowGraph getBasicBlocks(const VS &IC)
    {
        const int n = IC.size();

        int maxLabel=0;
        for(int i=0;i<n;i++)
        {
            maxLabel=max(maxLabel,isLabel(IC[i]));
        }

        VI labtoId(maxLabel+1,0);
        vector<bool> isLeader(n,false);
        isLeader[0]=true;

        for(int i=0;i<n;i++)
        {
            int lab=isLabel(IC[i]);
            if(lab!=-1)
            {
                labtoId[lab]=i;
                isLeader[i]=true;
            }
        }

        VII in,out;
        in=out=VII(n,VI(0));

        for(int i=0;i<n;i++)
        {
            int destLab=hasGoto(IC[i]);
            if(destLab!=-1)
            {
                int j=labtoId[destLab];
                if(startsWith(IC[i],"ifZ")&&i+1<n)
                {
                    out[i].push_back(i+1);
                    in[i+1].push_back(i);
                    isLeader[i+1]=true;
                }
                out[i].push_back(j);
                in[j].push_back(i);
            }
            else if(i<n-1)
            {
                out[i].push_back(i+1);
                in[i+1].push_back(i);
            }
        }

        // printIO(in,out);

        int curr = -1;
        VI blockid(n, -1);

        for(int i = 0; i < n; i++)
        {
            if(in.size()==0&&i!=0)
                continue;
            if(isLeader[i]||in[i].size()>1)
            {
                curr++;
                blockid[i] = curr;
            }
            else if(out[i].size()>=1)
            {
                blockid[i] = curr;
            }
        }

        FlowGraph result;
        result.basicBlocks=VII(curr+1,VI(0));
        result.CFG=VII(curr+1,VI(0));

        for(int i=0;i<n;i++)
        {
            result.basicBlocks[blockid[i]].push_back(i);
            if(i+1==n||blockid[i]!=blockid[i+1])
            {
                for(int j:out[i])
                    result.CFG[blockid[i]].push_back(blockid[j]);
            }
        }

        return result;
    }
};

class Part2
{
public:
    void constantFoldingPropagation(VS &IC)
    {
        map<string,int> constTable;
        bool changed;
        do
        {
            changed = false;
            for(string &line : IC)
            {
                if(line.empty())
                    continue;
                if(line.find('=') == string::npos)
                    continue; 
                
                auto [lhs,rhs] = splitAtEqual(line);
                if (lhs.empty())
                    continue; 

                VS tokens = splitExpression(rhs);
                auto [canEval, result] = evaluateExpression(tokens, constTable);
                
                if(canEval)
                {
                    constTable[lhs] = result;

                    string newLine = lhs + " = " + to_string(result);
                    if(line != newLine)
                    {
                        line = newLine;
                        changed = true; 
                    }
                }
                else
                {
                    if (constTable.count(lhs))
                    {
                        constTable.erase(lhs);
                    }

                    string newRhs = "";
                    bool rhsChanged = false;
                    for (const string& token : tokens)
                    {
                        if (constTable.count(token))
                        {
                            newRhs += to_string(constTable.at(token));
                            rhsChanged = true;
                        }
                        else
                        {
                            newRhs += token;
                        }
                        newRhs += " ";
                    }
                    
                    if (rhsChanged)
                    {
                        string newLine = lhs + " = " + trim(newRhs);
                        if (line != newLine)
                        {
                            line = newLine;
                            changed = true;
                        }
                    }
                }
            }
        }
        while(changed);
    }

    bool commonSubexpressionElimination(VS &IC)
    {
        map<string,string> expressions; 
        map<string,string> values;      
        map<string,string> preferred;   
        bool changed = false;

        for(const string &line : IC)
        {
            if(line.empty())
                continue;
            
            auto [lhs,rhs] = splitAtEqual(line);
            if(rhs.empty())
                continue;
            
            if(isNumber(rhs))
            {
                values[lhs] = rhs;
                if(!preferred.count(rhs) || (lhs[0] != 't' && preferred[rhs][0] == 't'))
                {
                    preferred[rhs] = lhs;
                }
                continue;
            }

            VS tokens = splitExpression(rhs);
            if(tokens.size() == 1) 
            {
                if(values.count(tokens[0]))
                {
                    string val = values[tokens[0]];
                    values[lhs] = val;
                    if(!preferred.count(val) || (lhs[0] != 't' && preferred[val][0] == 't'))
                    {
                        preferred[val] = lhs;
                    }
                }
                continue;
            }
            
            string normalizedExpr = normalizeExpression(tokens);
            if(!normalizedExpr.empty()) 
            {
                if(!expressions.count(normalizedExpr) || (lhs[0] != 't' && expressions[normalizedExpr][0] == 't'))
                {
                    expressions[normalizedExpr] = lhs;
                }
            }
        }

        for(string &line : IC)
        {
            if(line.empty())
                continue;
            
            auto [lhs,rhs] = splitAtEqual(line);
            if(rhs.empty())
                continue;

            VS tokens = splitExpression(rhs);
            string newLine = "";

            if(tokens.size() == 1) 
            {
                if(values.count(tokens[0]))
                {
                    string val = values[tokens[0]];
                    if(preferred.count(val) && lhs != preferred[val])
                    {
                        newLine = lhs + " = " + preferred[val];
                    }
                }
            }
            else 
            {
                string normalizedExpr = normalizeExpression(tokens);
                if(!normalizedExpr.empty() && expressions.count(normalizedExpr))
                {
                    string replacement = expressions[normalizedExpr];
                    if(lhs != replacement)
                    {
                         newLine = lhs + " = " + replacement;
                    }
                }
            }
            
            if(!newLine.empty() && line != newLine)
            {
                line = newLine;
                changed = true;
            }
        }
        return changed;
    }

    bool redundantCodeElimination(VS &IC)
    {
        set<string> usedVars;

        for(const string &line : IC)
        {
            if (line.empty())
                continue;
            VS tokens = splitExpression(line);
            if (tokens.empty())
                continue;

            if (tokens[0] == "ifZ") 
            {
                if (tokens.size() >= 2)
                    usedVars.insert(tokens[1]);
            }
            else if (tokens[0] == "print") 
            {
                if (tokens.size() >= 2)
                    usedVars.insert(tokens[1]);
            }
            else if (line.find('=') != string::npos)
            {
                auto [lhs, rhs] = splitAtEqual(line);
                if (rhs.empty())
                    continue;
                
                VS rhsTokens = splitExpression(rhs);
                for(const string &token : rhsTokens)
                {
                    if(token != "+" && token != "-" && token != "*" && token != "/" && 
                       token != "<" && token != ">" && token != "and" && !isNumber(token))
                    {
                        usedVars.insert(token);
                    }
                }
            }
        }

        VS newIC;
        bool changed = false;
        for(const string &line : IC)
        {
            if (line.empty())
                continue;

            if (line.find('=') != string::npos)
            {
                auto [lhs, rhs] = splitAtEqual(line);
                if (lhs.empty()) 
                {
                    newIC.push_back(line);
                    continue;
                }

                if (usedVars.count(lhs))
                {
                    newIC.push_back(line);
                }
                else
                {
                    changed = true; 
                }
            }
            else
            {
                newIC.push_back(line);
            }
        }

        if (changed)
        {
            IC = newIC;
        }
        return changed;
    }

    void optimize(VS &IC, FlowGraph &fg)
    {
        bool changed;
        do
        {
            VS prevIC = IC;
            constantFoldingPropagation(IC); 
            commonSubexpressionElimination(IC);
            redundantCodeElimination(IC);
            changed = (prevIC != IC);
        }
        while(changed); 

        cout << "\n=== After Constant Propagation,Folding & Common Subexpression Elimination ===" << endl;
        printIC(IC);
    }
};

int main()
{
    VS IC;
    int readfiles=readFiles(IC);
    if(readfiles!=0)
        return 0;

    cout << "=== Before Optimization ===" << endl;
    printIC(IC);
    Part1 getBB;
    FlowGraph fg = getBB.getBasicBlocks(IC);
    getBB.printFG(fg);
    Part2 foldPropEliminate;
    foldPropEliminate.optimize(IC,fg);
    return 0;
}