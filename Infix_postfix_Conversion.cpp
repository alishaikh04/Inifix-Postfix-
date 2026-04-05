#include <iostream>
using namespace std;

int totalcapacity = 50;
int top = -1;
char *arr;

void pushValue (char ch)
{
    if (top == totalcapacity - 1)
    {
        cout << "Stack Overflow..." << endl;
        return;
    }

    arr[++top] = ch;
}

char popValue ()
{
    if (top == -1)
    {
        cout << "Stack Underflow..." << endl;
        return -1;
    }
    return arr[top--];
}

char topmost ()
{
    if (top == -1) return -1;
    return arr[top];
}

bool isOperator (char exp)
{
    return (exp == '*' || exp == '/' || exp == '%' || exp == '+' 
             || exp == '-' || exp == '>' || exp == '<' || exp == '='
            || exp == '&' || exp == '|' );
}

int precedence (char ch)
{
    switch (ch)
    {
     case '*':
     case '%':
     case '/':
       return 5;

     case '+':
     case '-':
       return 4;

     case '<':
     case '>':
     case '=':
       return 3;

     case '&':
       return 2;

     case '|':
       return 1;

     default:
      return -1;
    }
}



int main ()
{

    arr = new char[totalcapacity];

    string infix = "";
    string postfix = "";
    cout << "Enter The Infix Value : ";
    cin >> infix;

for (int i = 0; i < infix.length(); i++)
{
    char ch = infix[i];

    if (ch >= 'a' && ch <= 'z')
    {
        postfix += ch;
    }
    else if (ch >= 'A' && ch <= 'z')
    {
        postfix += ch;
    }
    else if (ch >= '0' && ch <= '9')
    {
        postfix += ch;
    }
    else if (ch == '(')
    {
        pushValue(ch);
    }
    else if (ch == ')')
    {
        while (topmost() != '(')
        {
            postfix += popValue();
        }
        popValue();
    }
    else if (isOperator(ch))
    {
        while (top != -1 && precedence(topmost()) >= precedence(ch))
        {
            postfix += popValue();
        }
        pushValue(ch);
    }
}

 while (top != -1)
 {
    postfix += popValue();
 }

 cout << "PostFix Expreession  : ." << postfix << endl;

 return 0;

}