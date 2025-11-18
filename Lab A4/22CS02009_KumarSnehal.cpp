#include<bits/stdc++.h>
using namespace std;

const vector<string> NT={"P","S","S'"};
const vector<string> T={"b","c","d",";"};
vector<vector<vector<string>>> trans;

void DefaultInput()
{
    trans[0/*P*/].push_back({"b","S","c"});
    trans[1/*S*/].push_back({"d","S'"});
    trans[2/*S'*/].push_back({";","d","S'"});
    trans[2/*S'*/].push_back({"E"});
}

void printEverything()
{
    cout<<"Non Terminals: ";
    for(auto it:NT)
        cout<<it<<" ";
    cout<<endl<<"Terminals: ";
    for(auto it:T)
        cout<<it<<" ";
    cout<<endl<<"Transitions: "<<endl;
    for(int i=0;i<trans.size();i++)
        for(int j=0;j<trans[i].size();j++)
        {
            cout<<NT[i]<<" ->";
            for(int k=0;k<trans[i][j].size();k++)
                cout<<" "<<trans[i][j][k];
            cout<<endl;
        }
}

string input;

void printStep(const string &nt,const vector<string> &prod,const vector<string> &sentform,int matched_len)
{
    static int counter=1;
    cout<<endl<<"("<<counter++<<") ";
    cout<<nt<<"->";
    for(auto &s:prod)
        cout<<s;
    cout<<"\nSentential Form: ";
    cout<<input.substr(0,matched_len);
    for(auto &s:sentform)
        cout<<s;
    if(prod[0]=="E")
        matched_len++;
    cout<<"\nInput String: "<<input.substr(0,matched_len)<<"|"<<input.substr(matched_len);
    cout<<endl;
}

int findSymbol(const vector<string> &sentform,const string &sym)
{
    for(int i=0;i<sentform.size();++i)
        if(sentform[i]==sym)
            return i;
    return -1;
}

int isNonTerminal(string s)
{
    for(int i=0;i<NT.size();i++)
        if(NT[i]==s)
            return i;
    return -1;
}

bool isCurrentInputSymbol(string s,int curr_pos)
{
    if(curr_pos<input.size() && s==string(1,input[curr_pos]))
        return true;
    return false;
}

bool P(vector<string> sentform,int &matched_len);
bool S(vector<string> sentform,int &matched_len);
bool S_prime(vector<string> sentform,int &matched_len);

bool callProcedure(int i,vector<string> sentform,int &matched_len)
{
    if(i==1)
        return S(sentform,matched_len);
    if(i==2)
        return S_prime(sentform,matched_len);
    return P(sentform,matched_len);
}

bool P(vector<string> sentform,int &matched_len)
{
    const int i=0;
    for(int tr=0;tr<trans[i].size();tr++)
    {
        int saved_pos=matched_len;
        vector<string> next_form=sentform;
        int idx=findSymbol(next_form,"P");
        if(idx!=-1)
        {
            next_form.erase(next_form.begin()+idx);
            next_form.insert(next_form.begin()+idx,trans[i][tr].begin(),trans[i][tr].end());
        }
        printStep(NT[i],trans[i][tr],next_form,matched_len);

        bool ok=true;
        vector<string> temp_form=next_form;
        int curr_pos=matched_len;
        for(int k=0;k<trans[i][tr].size();k++)
        {
            string symbol=trans[i][tr][k];
            int nt=isNonTerminal(symbol);
            if(nt>-1)
            {
                int nt_idx=findSymbol(temp_form,symbol);
                if(nt_idx!=-1)
                {
                    vector<string> rec_form=temp_form;
                    ok&=callProcedure(nt,rec_form,curr_pos);
                    temp_form.erase(temp_form.begin()+nt_idx);
                }
                else
                {
                    ok=false;
                    break;
                }
            }
            else if(symbol=="E")
            {
                continue;
            }
            else if(isCurrentInputSymbol(symbol,curr_pos))
            {
                curr_pos++;
                auto it=find(temp_form.begin(),temp_form.end(),symbol);
                if(it!=temp_form.end())
                    temp_form.erase(it);
            }
            else
            {
                ok=false;
                break;
            }
        }
        if(ok)
        {
            matched_len=curr_pos;
            return true;
        }
        cout<<"(Backtrack)"<<endl;
        matched_len=saved_pos;
    }
    return false;
}

bool S(vector<string> sentform,int &matched_len)
{
    const int i=1;
    for(int tr=0;tr<trans[i].size();tr++)
    {
        int saved_pos=matched_len;
        vector<string> next_form=sentform;
        int idx=findSymbol(next_form,"S");
        if(idx!=-1)
        {
            next_form.erase(next_form.begin()+idx);
            next_form.insert(next_form.begin()+idx,trans[i][tr].begin(),trans[i][tr].end());
        }
        printStep(NT[i],trans[i][tr],next_form,matched_len);

        bool ok=true;
        vector<string> temp_form=next_form;
        int curr_pos=matched_len;
        for(int k=0;k<trans[i][tr].size();k++)
        {
            string symbol=trans[i][tr][k];
            int nt=isNonTerminal(symbol);
            if(nt>-1)
            {
                int nt_idx=findSymbol(temp_form,symbol);
                if(nt_idx!=-1)
                {
                    vector<string> rec_form=temp_form;
                    ok&=callProcedure(nt,rec_form,curr_pos);
                    temp_form.erase(temp_form.begin()+nt_idx);
                }
                else
                {
                    ok=false;
                    break;
                }
            }
            else if(symbol=="E")
            {
                continue;
            }
            else if(isCurrentInputSymbol(symbol,curr_pos))
            {
                curr_pos++;
                auto it=find(temp_form.begin(),temp_form.end(),symbol);
                if(it!=temp_form.end())
                    temp_form.erase(it);
            }
            else
            {
                ok=false;
                break;
            }
        }
        if(ok)
        {
            matched_len=curr_pos;
            return true;
        }
        cout<<"(Backtrack)"<<endl;
        matched_len=saved_pos;
    }
    return false;
}

bool S_prime(vector<string> sentform,int &matched_len)
{
    const int i=2;
    for(int tr=0;tr<trans[i].size();tr++)
    {
        int saved_pos=matched_len;
        vector<string> next_form=sentform;
        int idx=findSymbol(next_form,"S'");
        if(idx!=-1)
        {
            next_form.erase(next_form.begin()+idx);
            next_form.insert(next_form.begin()+idx,trans[i][tr].begin(),trans[i][tr].end());
        }
        printStep(NT[i],trans[i][tr],next_form,matched_len);

        bool ok=true;
        vector<string> temp_form=next_form;
        int curr_pos=matched_len;
        for(int k=0;k<trans[i][tr].size();k++)
        {
            string symbol=trans[i][tr][k];
            int nt=isNonTerminal(symbol);
            if(nt>-1)
            {
                int nt_idx=findSymbol(temp_form,symbol);
                if(nt_idx!=-1)
                {
                    vector<string> rec_form=temp_form;
                    ok&=callProcedure(nt,rec_form,curr_pos);
                    temp_form.erase(temp_form.begin()+nt_idx);
                }
                else
                {
                    ok=false;
                    break;
                }
            }
            else if(symbol=="E")
            {
                continue;
            }
            else if(isCurrentInputSymbol(symbol,curr_pos))
            {
                curr_pos++;
                auto it=find(temp_form.begin(),temp_form.end(),symbol);
                if(it!=temp_form.end())
                    temp_form.erase(it);
            }
            else
            {
                ok=false;
                break;
            }
        }
        if(ok)
        {
            matched_len=curr_pos;
            return true;
        }
        cout<<"(Backtrack)"<<endl;
        matched_len=saved_pos;
    }
    return false;
}

int main()
{
    trans=vector<vector<vector<string>>>(NT.size());
    DefaultInput();
    printEverything();

    cout<<"Enter input string: ";
    cin>>input;

    int matched_len=0;
    bool accepted=P({"P"},matched_len);
    cout<<endl;
    cout<<(accepted && matched_len==input.size()?"Accepted":"Not Accepted")<<endl;
    return 0;
}