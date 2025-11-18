#include <bits/stdc++.h>
using namespace std;

bool isDigit(char ch)
{
    return (ch>='0'&&ch<='9');
}

bool isLetter(char ch)
{
    return ((ch>='a'&&ch<='z')||(ch>='A'&&ch<='Z'));
}

bool isOp(char ch)
{
    return (ch=='<'||ch=='>'||ch=='=');
}

pair<string,string> parseLetter(string input, int &i, int n)
{
    map <pair<int/*Current State*/, char/*input*/>, int/*Next State*/> transition;

    transition.insert({{0,'i'},1});
    transition.insert({{1,'f'},2});
    transition.insert({{2,' '},3});
    transition.insert({{2,'\n'},3});

    transition.insert({{0,'t'},4});
    transition.insert({{4,'h'},5});
    transition.insert({{5,'e'},6});
    transition.insert({{6,'n'},7});
    transition.insert({{7,' '},8});
    transition.insert({{7,'\n'},8});
    
    transition.insert({{0,'e'},9});
    transition.insert({{9,'l'},10});
    transition.insert({{10,'s'},11});
    transition.insert({{11,'e'},12});
    transition.insert({{12,' '},13});
    transition.insert({{12,'\n'},13});

    int currState=0;
    string token="";
    while(i<n)
    {
        token+=input[i];
        if(currState==-1)
        {
            if(input[i]==' '||input[i]=='\n'||isOp(input[i]))
            {
                token.pop_back();
                i--;
                return {"id",token};
            }
        }
        else if(transition.find({currState,input[i]})==transition.end())
            currState=-1;
        else
        {
            currState=transition[{currState,input[i]}];
            switch(currState)
            {
                case 3:
                    i--;
                    return {"if"," "};
                case 8:
                    i--;
                    return {"then"," "};
                case 13:
                    i--;
                    return {"else"," "};
            }
        }
        i++;
    }
    return {"WRONG","ID"};
}

pair<string,string> parseDigit(string input, int &i, int n)
{
    int currState=0;
    string token="";
    while(i<n)
    {
        token+=input[i];
        if(input[i]=='.')
        {
            if(currState==0)
                currState=1;
            else
                return {"WRONG","NUMBER"};
        }
        else if(input[i]=='E')
        {
            if(currState!=0&&currState!=1)
                return {"WRONG","NUMBER"};
            i++;
            token+=input[i];
            if(input[i]!='+'&&input[i]!='-'&&!isDigit(input[i]))
                return {"WRONG","NUMBER"};
            currState=2;
        }
        else
        {
            if(input[i]==' '||input[i]=='\n'||isOp(input[i])||!isDigit(input[i]))
            {
                i--;
                token.pop_back();
                return {"number",token};
            }
            else if(!isDigit(input[i]))
                return {"WRONG","NUMBER"};
        }
        i++;
    }
    return {"WRONG","NUMBER"};
}

pair<string,string> parseOp(string input, int &i, int n)
{
    map <pair<int/*Current State*/, char/*input*/>, int/*Next State*/> transition;

    transition.insert({{0,'<'},1});
    transition.insert({{1,'='},2});
    transition.insert({{1,'>'},3});

    transition.insert({{0,'='},4});

    transition.insert({{0,'>'},5});
    transition.insert({{5,'='},6});

    int currState=0;
    while(i<n)
    {
        if(transition.find({currState,input[i]})==transition.end())
        {
            switch(currState)
            {
                case 1:
                    i--;
                    return {"relop","<"};
                case 5:
                    i--;
                    return {"relop",">"};
                default:
                    return {"WRONG","OP"};
            }
        }
        else
        {
            currState=transition[{currState,input[i]}];
            i++;
            switch(currState)
            {
                case 2:
                    i--;
                    return {"relop","<="};
                case 3:
                    i--;
                    return {"relop","<>"};
                case 4:
                    i--;
                    return {"relop","="};
                case 6:
                    i--;
                    return {"relop",">="};
            }
        }
    }
    return {"WRONG","OP"};
}

vector<pair<string,string>> getTokens(string input)
{
    vector<pair<string,string>> output;
    int n=input.length();
    for(int i=0;i<n;i++)
    {
        if(input[i]==' '||input[i]=='\n')
            continue;
        else if(isLetter(input[i]))
            output.push_back(parseLetter(input, i, n));
        else if(isDigit(input[i]))
            output.push_back(parseDigit(input, i, n));
        else if(isOp(input[i]))
            output.push_back(parseOp(input, i, n));
    }
    return output;
}

void printToken(pair<string,string> token)
{
    cout<<"("<<token.first<<", "<<token.second<<")"<<endl;
}

int main()
{
    string input;
    getline(cin,input);
    input.push_back('\n');
    vector<pair<string,string>> output=getTokens(input);
    int n=output.size();
    for(int i=0;i<n;i++)
    {
        printToken(output[i]);
    }
}