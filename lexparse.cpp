#include<bits/stdc++.h>
using namespace std;

enum Token{
    tok_eof = -1,
    tok_def = -2,
    tok_extern = -3,
    tok_id = -4,
    tok_num = -5
};

static string idStr; // populated when token = tok_id
static double numVal; // populated when token = tok_num (only one data type in language i.e. double)

static int gettok(){
    static int lastChar = '\0';
    while(isspace(lastChar))
        lastChar = getchar();
    
    if(isalpha(lastChar)){
        string curr = "";
        while(isalnum(lastChar)){
            curr.push_back(char(lastChar));
            lastChar = getchar();
        }
        if(curr == "def"){
            return tok_def;
        }
        else if(curr == "extern"){
            return tok_extern;
        }
        else{
            idStr = curr;
            return tok_id;
        }
    }
    else if(isdigit(lastChar) || lastChar == '.'){
        string curr = "";
        while (isdigit(lastChar) || lastChar == '.')
        {
            curr.push_back(char(lastChar));
            lastChar = getchar();
        }
        numVal = strtod(curr.c_str(),nullptr);
        return tok_num;
    }
    else if(lastChar == '#'){
        lastChar = getchar();
        while(lastChar != '\n' && lastChar != EOF && lastChar != '\r')
            lastChar = getchar();
        if(lastChar != EOF){
            lastChar = getchar();
            return gettok();
        }

        return tok_eof;
    }
    else if(lastChar == EOF)
        return tok_eof;
    else {
        int curr = lastChar;
        lastChar = getchar();
        return curr;
    }
}

namespace {

    

}
