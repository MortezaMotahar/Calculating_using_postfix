#include <iostream>
#include <string>
#include <cmath>
using namespace std;
template<class T,int MAX>
class stack
{
private:
    T arr[MAX];
    int top;
public:
    stack()
    {
        top=-1;
    }
    bool empty()
    {
        if(top == -1)
            return true;
        return false;
    }
    bool push(T x)
    {
        if(top == MAX - 1)
            return false;
        arr[++top] = x;
        return true;
    }
    T pop()
    {
        if(empty())
        {
            cout<<"stack is empty";
            exit(1);
        }
        return arr[top--];
    }
    T stacktop()
    {
        if(empty())
        {
            cout<<"stack is empty";
            exit(1);
        }
        return arr[top];
    }
};

int isoPerand (char op)
{
    return op == '+' || op =='-' || op == '*' || op =='/' || op=='^' || op=='!';
}

int Prcd(char op)
{
    if(op=='!')
        return 4;
    if(op=='^')
        return 3;
    if(op=='*' || op=='/')
        return 2;
    if(op=='+' || op=='-')
        return 1;
    return 0;
}

string Postfix(const string &exp)
{
    stack<char,100> input;
    string out ="";

    for(int i=0 ; i<exp.size() ; i++)
    {
        char ch = exp[i];
        if((ch>='a' && ch<='z') || (ch>='A' && ch<='Z'))
        {
            out += ch;
            out += ' ';
        }
        else if(ch == '(')
        {
            input.push(ch);
        }
        else if(ch == ')')
        {
            while (!input.empty() && input.stacktop()!='(')
            {
                out += input.stacktop();
                out += ' ';
                input.pop();
            }
            input.pop();
        }
        else if(isoPerand(ch))
        {
            if(ch=='-' && (i==0 || isoPerand(exp[i-1]) || exp[i-1]=='(')){
                input.push('~');
                continue;
            }
            if(ch=='!')
            {
                out += '!';
                continue;
            }
            while (!input.empty() && input.stacktop()!='(' && 
            (Prcd(input.stacktop())>Prcd(ch) || 
            (Prcd(input.stacktop()) == Prcd(ch) && ch !='^')))
            {
                out += input.stacktop();
                out += ' ';
                input.pop();
            }
            input.push(ch);
        }
    }
    while (!input.empty())
    {
        if(input.stacktop() != '(')
        {
            out += input.stacktop();
            out += ' ';
        }
        input.pop();
    }
    return out;
}

double dU(double a,char op)
{
    if(op=='~')
        return -a;
    if(op=='!')
    {
        double r=1;
        for(int i=1;i<=a;i++)
            r *= i;
        return r;
    }
    return 0;
}

double dB(double a,double b,char op)
{
    if(op == '+')
        return a+b;
    if(op == '-')
        return a-b;
    if(op == '*')
        return a*b;
    if(op == '/')
        return a/b;
    if(op == '^')
        return pow(a,b);
    return 0;
}
double evalPostfix(string postfix)
{
    stack<double,100> st;   
    for(int i=0 ; i<postfix.size() ; i++)
    {
        char c = postfix[i];
        if((c>='a' && c<='z') || (c>='A' && c<='Z'))
        {
            double x;
            cout<<"Enter value of "<<c<<": ";
            cin>>x;
            st.push(x);
        }

        else if(c == '~' || c == '!' )
        {
            double a=st.stacktop();
            st.pop();
            st.push(dU(a,c));
        }

        else if(isoPerand(c))
        {
            double b=st.stacktop();
            st.pop();
            double a=st.stacktop();
            st.pop();
            st.push(dB(a,b,c));
        }
    }
    return st.stacktop();
}

int main()
{
    string exp;
    cout<<"Enter expression: ";
    cin>>exp;
    string postfix = Postfix(exp);
    cout<<"Postfix: "<<postfix<<endl;
    double result = evalPostfix(postfix);
    cout<<"Resul= "<<result<<endl;
    return 0;
}