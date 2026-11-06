/** main.cpp
 * 
 * @name Isior Manning
 * @class CS2C with Prof. David Harden
 * @date 04/09/2024
 * 
 * This file contains functions for evaluating an infix 
 * expression. 
*/

#include <stack>
#include <iostream>
using namespace std;

// main function to test the infix expression functions

// Forward declaration of evaluateInfix function
int evaluateInfix(string infixExpression);
string infixToPostfix(string infixExpression);

int main() {
    string infixExpression;
    cout << "Enter an infix expression: ";
    getline(cin, infixExpression);

    int result = evaluateInfix(infixExpression);
    cout << "Result: " << result << endl;

    return 0;
}

/**
 * @brief function that returns precedence of an operator
 * 
 * @details the function only considers +, -, *, and /. It does not
 * consider unary operators. If the user enters an unexpected operator,
 * then the function returns -1.
 * 
 * @param op a character representing the operator. Notice that the name
 * "op" is used instead of "operator" since "operator" is a keyword.
 * 
 * @return an integer representing the precedence of the operator or -1
 * if the user enters an unallowed operator character.
*/
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return -1;
}

/**
 * @brief Converts an infix expression to a postfix expression.
 * 
 * @details This function takes an infix expression as input and converts it to a 
 * postfix expression using the shunting-yard algorithm. The resulting postfix 
 * expression is returned as a string.
 * 
 * @param infixExpression The infix expression to be converted to postfix.
 * 
 * @return The resulting postfix expression as a string.
*/
string infixToPostfix(string infixExpression)  {
    string postfix = "";
    stack<char> my_stack;

    for (char character : infixExpression) {
        // if the character is a single digit from 0 to 9
        if (isdigit(character)) postfix += character;
    
        else if (character == '(') my_stack.push(character);

        else if (character == ')') {
            while (my_stack.top() != '(') {
                postfix += my_stack.top();
                my_stack.pop();
            }
            my_stack.pop(); // Remove '(' from the stack

        // if character is an operator
        } else { 
            while (!my_stack.empty() && my_stack.top() != '(' 
            && precedence(character) <= precedence(my_stack.top())) {
                postfix += my_stack.top();
                my_stack.pop();
            }
            my_stack.push(character);
        }
    }

    while (!my_stack.empty()) {
        postfix += my_stack.top();
        my_stack.pop();
    }

    return postfix;
}

/**
 * @brief Performs arithmetic operations based on the operator.
 * 
 * 
 * @param op The operator ('+', '-', '*', or '/').
 * @param operand1 The first operand.
 * @param operand2 The second operand.
 * 
 * @return The result of the arithmetic operation.
 */
int performOperation(char op, int operand1, int operand2) {
    int result;

    switch (op) {
        case '+': result = operand1 + operand2; break;
        case '-': result = operand1 - operand2; break;
        case '*': result = operand1 * operand2; break;
        case '/': result = operand1 / operand2; break;
    }   

    return result;
}

/**
 * @brief Evaluates a postfix expression and returns the result.
 * 
 * @details This function takes a postfix expression as input and evaluates it to 
 * obtain the result. It supports basic arithmetic operations: addition (+), 
 * subtraction (-), multiplication (*), and division (/).
 * 
 * @param postfixExpression The postfix expression to be evaluated.
 * 
 * @return The result of the evaluation.
 */
int evaluatePostfix(string postfixExpression) {
    stack<int> my_stack;

    for (char character : postfixExpression) {
        if (isdigit(character)) {
            my_stack.push(character - '0');

        // Character is an operator ('+', '-', '/', or '*')
        } else {
            int operand2 = my_stack.top();
            my_stack.pop();

            int operand1 = my_stack.top();
            my_stack.pop();

            // Perform the operation based on the operator
            int result = performOperation(character, operand1, operand2);
            
            // Push the result back onto the stack
            my_stack.push(result);
        }
    }
    // The final result will be on top of the stack
    return my_stack.top();
}

/**
 * @brief Evaluates an infix expression and returns the result.
 * 
 * @details This function evaluates an infix expression by first converting it 
 * to a postfix expression and then evaluating 
 * the resulting postfix expression to obtain the final result.
 * 
 * @param infixExpression The infix expression to be evaluated.
 * 
 * @return The result of the evaluation.
 */
int evaluateInfix(string infixExpression) {
    string postfixExpression = infixToPostfix(infixExpression);
    return evaluatePostfix(postfixExpression);
}
