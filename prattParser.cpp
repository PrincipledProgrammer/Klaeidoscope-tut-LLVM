#include<bits/stdc++.h>
using namespace std;

/* Basic Calculator grammar:

    PROG : EXPR ';'
    EXPR : EXPR + EXPR | EXPR - EXPR | FACTOR
    FACTOR : FACTOR * FACTOR | FACTOR / FACTOR | NUM

    Input: 1 + 2 * 3
    Output : (+1 (* 2 3))

    1. The above level based method of implementing operator precedence , can be replaced
    with Pratt parsing using only a single function parseExpr()

    2. It also resolves left recursion without explicit grammar restructuring 
*/

enum class tokType {OP,NUM,DEL,END};

struct Token{
    tokType type;
    string text;
};

class Lexer{
    string src;
    size_t pos = 0;

    public:
        Lexer(string s):src(move(s)){}

        Token next(){
            while(pos < src.size() && isspace(src[pos]))
                ++pos;
            if(pos >= src.size())
                return {tokType::END, ""};

            if(isdigit(src[pos])){
                string curr = "";
                do{
                    curr.push_back(src[pos]);
                    ++pos;
                } while (pos < src.size() && isdigit(src[pos]));

                return {tokType::NUM, curr};
            }
            char c = src[pos++];
            if (c == ';')
                return {tokType::DEL, string(1, c)};
            else if(c == '+' || c == '-' || c == '*' || c == '/')
                return {tokType::OP, string(1, c)};

            throw runtime_error(string("Unexpected character: ") + c);
        }
};

struct Expr{
    string op;
    unique_ptr<Expr> left, right;

    public:
    string toString() const{
        if(!left && !right)
            return op;
        return "(" + op + " " + left->toString() + " , " + right->toString() + ")";
    }
};

class Parser{
    Lexer lexer;
    Token curr;

    void advance() { curr = lexer.next(); }

    pair<int,int> infixBindingPower(const string& op){
        if(op == "+" || op == "-")
            return {1,2};
        else if(op == "*" || op == "/")
            return {3, 4};
        return {-1, -1};
    }

    public:
        Parser(Lexer l) : lexer(move(l)) { advance(); }

        // implements pratt parsing 
        unique_ptr<Expr> parseExpr(int min_bp = 0){
            // NOD
            if (curr.type != tokType::NUM)
            {
                throw runtime_error("Expected number, got: " + curr.text);
            }
            auto lhs = make_unique<Expr>(Expr{curr.text, nullptr, nullptr});
            advance();

            // loop (for handling the + or - operators )
            while(curr.type == tokType::OP){
                string op = curr.text;
                // find the power of the current operator ( basically finding if the operator is * or / )
                auto [lbp, rbp] = infixBindingPower(op);
                if(lbp < min_bp) // if power of the the previous operator is larger then break
                    break;
                // else if the next operator binds more strongly then recursively build the right subtree
                advance();
                auto rhs = parseExpr(rbp);
                lhs = make_unique<Expr>(Expr{move(op), move(lhs), move(rhs)});
            }
            return lhs;
        }

        unique_ptr<Expr> parseProg(){
            auto expr = parseExpr(0);
            if (curr.type == tokType::DEL)
            {
                advance();
            }
            return expr;
        }
};

int main(){
    string input = "1+2*3";
    Parser temp{Lexer(input)};

    auto ast = temp.parseProg();

    cout << "Input : " << input << endl;
    cout << "Output : " << ast->toString() << endl;
}