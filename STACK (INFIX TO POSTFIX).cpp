#include <iostream>
#include <string>
#include <cctype>   
using namespace std;

class CharStack {
    int topIndex;
    int capacity;
    char *arr;
public:
    CharStack(int cap = 1000) {
        capacity = cap;
        arr = new char[capacity];
        topIndex = -1;
    }
    ~CharStack() { delete[] arr; }
    bool isEmpty() const { return topIndex == -1; }
    bool isFull() const { return topIndex == capacity - 1; }
    void push(char c) {
        if (!isFull()) arr[++topIndex] = c;
        else {
            
        }
    }
    char pop() {
        if (!isEmpty()) return arr[topIndex--];
        return '\0';
    }
    char peek() const {
        if (!isEmpty()) return arr[topIndex];
        return '\0';
    }
};

int precedence(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}


bool isRightAssociative(char op) {
    return op == '^';
}

bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}


string infixToPostfix(const string &infix) {
    CharStack st((int)infix.size() + 10);
    string output;
    int n = (int)infix.size();
    for (int i = 0; i < n; ) {
        char c = infix[i];

        if (isspace((unsigned char)c)) { ++i; continue; }
        if (isalpha((unsigned char)c) || isdigit((unsigned char)c)) {
            string token;
            while (i < n && (isalpha((unsigned char)infix[i]) || isdigit((unsigned char)infix[i]) || infix[i]=='_')) {
                token.push_back(infix[i]);
                ++i;
            }
            if (!output.empty()) output.push_back(' ');
            output += token;
        }
        else if (c == '(') {
            st.push(c);
            ++i;
        }
        else if (c == ')') {
            while (!st.isEmpty() && st.peek() != '(') {
                if (!output.empty()) output.push_back(' ');
                output.push_back(st.pop());
            }
            if (!st.isEmpty() && st.peek() == '(') st.pop();
            ++i;
        }
        else if (isOperator(c)) {
            char op = c;
            while (!st.isEmpty() && isOperator(st.peek())) {
                char topOp = st.peek();
                int pTop = precedence(topOp);
                int pCurr = precedence(op);
                if ( (isRightAssociative(op) && pCurr < pTop) ||
                     (!isRightAssociative(op) && pCurr <= pTop) ) {
                    if (!output.empty()) output.push_back(' ');
                    output.push_back(st.pop());
                } else break;
            }
            st.push(op);
            ++i;
        }
        else {
            ++i;
        }
    }
    while (!st.isEmpty()) {
        char t = st.pop();
        if (t == '(' || t == ')') continue; 
        if (!output.empty()) output.push_back(' ');
        output.push_back(t);
    }

    return output;
}

int main() {
    cout << "Enter infix expression (operators: + - * / ^ , parentheses allowed):\n";
    string line;
    getline(cin, line);

    string postfix = infixToPostfix(line);
    cout << "\nPostfix expression:\n" << postfix << "\n";
    return 0;
}
