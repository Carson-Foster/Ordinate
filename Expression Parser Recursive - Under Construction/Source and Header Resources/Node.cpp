#include "Node.h"
#include <iostream>
#include <string>
using std::string;

/* Used to set the node operator of the current node.
 *
 * unsigned char new_operator: the operator that the
 * current node will obtain.
 *
 */
void Node::set_node_operator(unsigned char new_operator)
{

    if (new_operator == '^')
    {
        node_operator = 1;
    }
    else if (new_operator == '*')
    {
        node_operator = 2;
    }
    else if (new_operator == '/')
    {
        node_operator = 3;
    }
    else if (new_operator == '+')
    {
        node_operator = 4;
    }
    else if (new_operator == '-')
    {
        node_operator = 5;
    }
}

/* Used to get the node operator of the current node. construct_expression_tree()
 * uses this method to compare operators of different nodes to configure precedence.
 */
unsigned char Node::get_node_operator()
{
    return node_operator;
}

/* Used to get the layer of the current node. construct_expression_tree()
 * uses this method to compare layers of different nodes to configure precedence.
 */
signed char Node::get_layer()
{

    return layer;
}

/* Used to set the layer of the current node.
 *
 * unsigned char new_operator: the layer that the
 * current node will obtain.
 *
 *unsigned char *lwst_lyr: address pointing to the
 * variable that stores the value of the lowest node
 * layer. Used later by expression_evaluator() to begin
 * computing operations from the highest precedence
 * nodes to the lowest precedence nodes.
 */
void Node::set_layer(signed char new_layer)
{
    layer = new_layer;
}
/* Used to return the address of the current node's result.
 *
 * Returns the pointer to the result attribute of type oper_t.
 * The result address of the current node will be equal to the
 * operand address of the next node that the current node points to.
 * Thus, the result variable type must be the same as the
 * operand variable type, even though the content of the result address
 * will only ever be of type float.
 *
 */
oper_t *Node::get_result()
{

    return result;
}

/* Used to set the address of the current node's result.
 *
 * construct_expression_tree() uses this method to configure
 * relationships between nodes in the node array: which results point
 * to which node operands, etc. to properly construct the node array into
 * a format such that the expression_evaluator() function will return
 * the correct f(x) value for a given x value.
 */
void Node::set_result(oper_t *new_result)
{
    result = new_result;
}

/* Used to get the bracket depth of the current node. construct_expression_tree()
 * uses this method to compare bracket depths of different nodes to configure precedence.
 *
 * It is also used to decide when an operand is assigned to the
 * left operator the right operator.
 */
unsigned char Node::get_bracket_depth()
{
    return bracket_depth;
}

/* Used to set the bracket depth of the current node. construct_expression_tree()
 * uses this method to establish the bracket depths of different nodes to configure precedence.
 *
 */
void Node::set_bracket_depth(unsigned char depth)
{
    bracket_depth = depth;
}

/* Used to get the index of the current node's operator in the function
 * expression string. This method isn't actually used, but I included it
 * to practice encapsulation.
 */
unsigned char Node::get_operator_index()
{

    return operator_index;
}

/* Used to set the index of the current node's operator in the function
 * expression string.
 */
void Node::set_operator_index(unsigned char new_index)
{

    operator_index = new_index;
}
