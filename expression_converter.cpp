#include <iostream>
#include <cstring>
#include <cctype>
#include <cmath>
using namespace std;

struct Node {
    char data;
    Node* left;
    Node* right;
};

Node* newNode(char c) {
    Node* n = new Node;
    n->data = c;
    n->left = NULL;
    n->right = NULL;
    return n;
}

//Stack of characters (for infix to postfix)
char stack[100];
int top = -1;

void push(char c)  { stack[++top] = c; }
char pop()         { return stack[top--]; }
char peek()        { return stack[top]; }

//Stack of tree nodes
Node* nodeStack[100];
int nodeTop = -1;

void pushNode(Node* n)  { nodeStack[++nodeTop] = n; }
Node* popNode()         { return nodeStack[nodeTop--]; }

int hasError = 0;

//Helper functions
int isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

int precedence(char c) {
    if (c == '^') return 3;
    if (c == '*' || c == '/') return 2;
    if (c == '+' || c == '-') return 1;
    return 0;
}

double calculate(double a, double b, char op) {
    if (op == '+') return a + b;
    if (op == '-') return a - b;
    if (op == '*') return a * b;
    if (op == '^') return pow(a, b);
    if (b == 0) {
        hasError = 1;
        return 0;
    }
    return a / b;
}

const char* validate(char infix[]) {
    int expectOperand = 1;
    int depth = 0;
    int count = 0;

    for (int i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];

        if (c == ' ') continue;
        count++;

        if (isalnum(c)) {
            if (!expectOperand) return "operator missing between operands";
            expectOperand = 0;
        }
        else if (c == '(') {
            if (!expectOperand) return "operator missing before '('";
            depth++;
        }
        else if (c == ')') {
            if (expectOperand) return "operand missing before ')'";
            if (depth == 0) return "brackets do not match";
            depth--;
        }
        else if (isOperator(c)) {
            if (expectOperand) return "operator in the wrong place";
            expectOperand = 1;
        }
        else {
            return "invalid character";
        }
    }

    if (count == 0) return "empty expression";
    if (expectOperand) return "expression ends with an operator";
    if (depth > 0) return "brackets do not match";
    return NULL;
}

//Infix to Postfix
void infixToPostfix(char infix[], char postfix[]) {
    int j = 0;
    top = -1;

    for (int i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];

        if (c == ' ') {
            continue;
        }
        else if (isalnum(c)) {              // operand: send straight to output
            postfix[j++] = c;
        }
        else if (c == '(') {                // opening bracket: push
            push(c);
        }
        else if (c == ')') {                // closing bracket: pop until '('
            while (peek() != '(') {
                postfix[j++] = pop();
            }
            pop();                          // remove '('
        }
        else {                              // operator
            while (top != -1 && peek() != '(') {
                int p1 = precedence(peek());
                int p2 = precedence(c);
                // pop if the top is stronger, or equal (but ^ goes right to left, so it waits)
                if (p1 > p2 || (p1 == p2 && c != '^')) {
                    postfix[j++] = pop();
                } else {
                    break;
                }
            }
            push(c);
        }
    }

    while (top != -1) {                     // empty the stack
        postfix[j++] = pop();
    }
    postfix[j] = '\0';
}

//Build the expression tree from postfix
Node* buildTree(char postfix[]) {
    nodeTop = -1;

    for (int i = 0; postfix[i] != '\0'; i++) {
        char c = postfix[i];
        Node* node = newNode(c);

        if (isOperator(c)) {
            node->right = popNode();        // the second operand was pushed last
            node->left = popNode();
        }
        pushNode(node);                     // operands and finished sub-trees go on the stack
    }
    return popNode();                       // the last node is the root
}

//Evaluate the tree
double evaluate(Node* root) {
    if (root->left == NULL && root->right == NULL) {    // leaf: a number
        return root->data - '0';
    }
    double a = evaluate(root->left);
    double b = evaluate(root->right);
    return calculate(a, b, root->data);
}

//Tree display and cleanup
void printPreorder(Node* root) {
    if (root == NULL) return;
    cout << root->data;
    printPreorder(root->left);
    printPreorder(root->right);
}

// Printt
void printTree(Node* root, int level) {
    if (root == NULL) return;
    printTree(root->right, level + 1);
    for (int i = 0; i < level; i++) cout << "    ";
    cout << root->data << endl;
    printTree(root->left, level + 1);
}

void deleteTree(Node* root) {
    if (root == NULL) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int hasLetters(char s[]) {
    for (int i = 0; s[i] != '\0'; i++) {
        if (isalpha(s[i])) return 1;
    }
    return 0;
}

// Main
int main() {
    char expr[100], postfix[100];
    cout << "Expression Converter and Calculator\n";
    while (true) {
        cout << "\nEnter an infix expression (or type quit): ";
        if (!cin.getline(expr, 100)) break;
        if (strcmp(expr, "quit") == 0) break;

        // Step 1: reject invalid expressions
        const char* problem = validate(expr);
        if (problem != NULL) {
            cout << "Invalid expression: " << problem << endl;
            continue;
        }

        //postfix
        infixToPostfix(expr, postfix);
        cout << "Postfix: " << postfix << endl;

        //expression tree
        Node* root = buildTree(postfix);
        cout << "Prefix (preorder of the tree): ";
        printPreorder(root);
        cout << "\nExpression tree (sideways):\n";
        printTree(root, 0);

        //result
        if (hasLetters(postfix)) {
            cout << "Result: cannot be calculated because the expression has letters" << endl;
        } else {
            hasError = 0;
            double ans = evaluate(root);
            if (hasError) cout << "Error: division by zero" << endl;
            else cout << "Result: " << ans << endl;
        }

        deleteTree(root);
    }
    cout << "Goodbye." << endl;
    return 0;
}

