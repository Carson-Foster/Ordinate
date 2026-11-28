#pragma once
#include <iostream>
#include <string>
#include <math.h>

using std::string;

// variable type oper_t is used to store the
// values of the operands. The operands can
// either be a constant floating point
// number or a placeholder for variable
// x:
typedef union
{
    float literal;
    char variable;
} oper_t;

class Node
{

private:
    // 1 = exponent, 2 = multiplication, 3 = division, 4 = addition, 5 = subtraction
    unsigned char node_operator;

    // index number @ which operator occurs in the string expression
    unsigned char operator_index;

    // defines what layer / operator precedence the node has
    signed char layer;

    // Dereferenced pointer holds the result of this node operation.
    // Points to the operand(s) of the next node.
    oper_t *result;

    unsigned char bracket_depth;

    // Holds the values of the operands.

public:
    oper_t operands[2];

    unsigned char get_bracket_depth();
    void set_bracket_depth(unsigned char depth);

    unsigned char get_node_operator();
    void set_node_operator(unsigned char new_operator);

    signed char get_layer();
    void set_layer(signed char new_layer);

    oper_t *get_result();
    void set_result(oper_t *new_result);

    unsigned char get_operator_index();
    void set_operator_index(unsigned char new_index);
};
