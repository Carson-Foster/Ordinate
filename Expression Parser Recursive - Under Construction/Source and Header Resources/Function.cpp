#include "Function.h"
#include <SDL3/SDL.h>

void Function::init_fcn(float dmin, float dmax, float stp_sz)
{
    fcn_area = 0;
    lwst_lyr = 0;
    range_min = 0;
    range_max = 0;
    grph_x_orign = 0;
    grph_y_orign = 0;

    dom_min = dmin;
    dom_max = dmax;
    h = stp_sz;

    val_cnt = (dom_max - dom_min) / h + 1;
    x_vals = new float[val_cnt];
    y_vals = new float[val_cnt];
    grph_pts = new SDL_FPoint[val_cnt];

    node_ary = new Node[node_cnt]; // Remember to delete[]
}

/* Used to check whether the current element in the expression string
 * is a multiplicative operator (*,/,^) or not. This check is needed
 * since the node array will be configured differently depending on
 * whether the operator is multiplicative or additive.
 *
 * char operator_char: the operator to check
 */

bool is_mult(char operator_char)
{

    if (operator_char == '^' || operator_char == '*' || operator_char == '/')
    {
        return true;
    }
    else
    {
        return false;
    }
}

/* Used to check whether the current element in the expression string
 * is an additive operator (+,-) or not. This check is needed
 * since the node array will be configured differently depending on
 * whether the operator is multiplicative or additive.
 *
 * char operator_char: the operator to check
 */
bool is_add(char operator_char)
{

    if (operator_char == '+' || operator_char == '-')
    {
        return true;
    }
    else
    {
        return false;
    }
}

/* Used to check whether the current element in the expression string
 * is an operator or not.
 *
 * char operator_char: the operator to check
 */
bool is_operator(char operator_char)
{
    if (is_mult(operator_char) || is_add(operator_char))
    {
        return true;
    }
    else
    {
        return false;
    }
}

/* Used to compare the relative precedence between two nodes.
 *
 * Node* node_ary: pointer to the array containing the nodes
 *
 * int j: index of the current node (current position in the
 * node array)
 *
 * int target_result_addr_i: the index of the node in the node
 * array whose result is being contested for precedence.
 *
 * You can think of the two nodes "competing" for
 * target_result_addr. The "winner" (lower precedence) of this
 * competition will have it's result point to this target address,
 * and the "loser" (higher precedence) will have its result point to
 * the first operand of the winner node.
 *
 * Returns true if node_ary[j] is higher precedence than
 * node_ary[target_result_addr_i], and will return false
 * otherwise.
 */
bool Function::is_higher_prec(int j, int target_result_addr_i)
{
    if (j != target_result_addr_i && node_ary[j].get_node_operator() <= node_ary[target_result_addr_i].get_node_operator() && node_ary[j].get_bracket_depth() == node_ary[target_result_addr_i].get_bracket_depth())
    {
        return true;
    }
    else
    {
        return false;
    }
}

/* Used to compare the relative precedence between two nodes.
 *
 * Node* node_ary: pointer to the array containing the nodes
 *
 * int j: index of the current node (current position in the
 * node array)
 *
 * int target_result_addr_i: the index of the node in the node
 * array whose result is being contested for precedence.
 *
 * You can think of the two nodes "competing" for
 * target_result_addr. The "winner" (lower precedence) of this
 * competition will have it's result point to this target address,
 * and the "loser" (higher precedence) will have its result point to
 * the first operand of the winner node.
 *
 * Returns true if node_ary[j] is lower precedence than
 * node_ary[target_result_addr_i], and will return false
 * otherwise.
 */
bool Function::is_lower_prec(int j, int target_result_addr_i)
{
    if (node_ary[j].get_node_operator() > node_ary[target_result_addr_i].get_node_operator() && node_ary[j].get_bracket_depth() == node_ary[target_result_addr_i].get_bracket_depth() || node_ary[j].get_bracket_depth() < node_ary[target_result_addr_i].get_bracket_depth())
    {
        return true;
    }
    else
    {
        return false;
    }
}

/* Used to decrease the layers of all lower nodes connected to node_ary[start_i].
 *
 * Node* node_ary: pointer to the array containing the nodes
 *
 * int start_i: index of the node to start the down-shift from
 *
 * int last_node_i: the index of the last node subject
 * to the down-shift
 *
 * unsigned char* lwst_lyr: address pointing to the
 * variable that stores the value of the lowest node
 * layer. Used later by expression_evaluator() to begin
 * computing operations from the highest precedence
 * nodes to the lowest precedence nodes.
 *
 * Returns true if node_ary[j] is higher precedence than
 * node_ary[target_result_addr_i], and will return false
 * otherwise.
 */
void Function::assign_layers(unsigned char root_j, unsigned char root_lvl)
{
    unsigned char lvl = root_lvl;
    char j_ary[2] = {-1, -1};
    unsigned char i1 = 0;

    node_ary[root_j].set_layer(lvl);
    lvl += 1;

    for (unsigned char i = 0; i < node_cnt; i++)
    {
        if (node_ary[i].get_result() == &node_ary[root_j].operands[0] || node_ary[i].get_result() == &node_ary[root_j].operands[1])
        {
            j_ary[i1] = i;
            i1++;
        }
        if (i1 == 2)
        {
            break;
        }
    }

    if (j_ary[0] != -1)
    {
        assign_layers(j_ary[0], lvl);

        if (lvl > lwst_lyr)
        {
            lwst_lyr = lvl;
        }
    }
    if (j_ary[1] != -1)
    {
        assign_layers(j_ary[1], lvl);

        if (lvl > lwst_lyr)
        {
            lwst_lyr = lvl;
        }
    }
}

/* Used to:
 *
 * 1) Determine whether the target operand is a variable or constant value
 * 2) Assign the appropriate value to the target operand.
 *
 * oper_t *operand: pointer to the target operand
 *
 * string expr: substring that contains the intended operand; "2.6",
 * "x", "40", etc.
 *
 * construct_expression_tree() uses this subroutine to assign the
 * correct values to the operands of each node.
 */
void assign_operand(oper_t *operand, string expr)
{

    float expr_to_float = 0;

    if (expr == "x")
    {
        (*operand).variable = 'x';
    }
    else
    {
        expr_to_float = stof(expr);
        (*operand).literal = expr_to_float;
    }
}

/* Used to assign the operator metadata for the current node during
 * expression tree configuration.
 *
 * Node* node_ary: pointer to the array containing the nodes.
 *
 * int j: index of the node in node_ary that is being configured.
 *
 * char oper: operator character assigned to the current node.
 *
 * int expr_i: index of the operator within the expression string.
 *
 * int brckt_dpth: bracket depth of the operator in the current
 * expression context.
 */
void Function::node_oper_assign(int j, char oper, int expr_i, int brckt_dpth)
{

    // Assign current operator to current node element:
    node_ary[j].set_node_operator(oper);

    // Assign operator index to current node element:
    node_ary[j].set_operator_index(expr_i);

    // Assign bracket_depth to current node element:
    node_ary[j].set_bracket_depth(brckt_dpth);
}

void Function::config_node_prop(oper_t *targ_node_result_addr, string oprnd_substr, oper_t *operand, int targ_i)
{
    node_ary[targ_i].set_result(targ_node_result_addr);

    assign_operand(operand, oprnd_substr);
}

int Function::config_node_ary(
    int num_nodes,
    int node_ary_i,
    string expr,
    unsigned char expr_sz,
    oper_t *root_addr,
    unsigned char bracket_dpth)
{

    // do not define j inside the for loop, it needs to be passed down from the function argument (required for proper recursion)
    int j = node_ary_i;

    int root_addr_i = node_ary_i;
    // The root address never changes but the node that points to the root address
    // can change, thus we can track its index in root_addr_i.

    // Initialize target operand address to the root address.
    oper_t *target_result_addr = root_addr;
    int target_result_addr_i = node_ary_i;

    unsigned char this_bracket_dpth = bracket_dpth;

    unsigned char expr_size = expr_sz;

    string operand_substr;
    float operand_substr_to_float;

    for (int i = 0; i < expr_size; i++)
    {
        // If the current element in the expression string is a (, we need to
        //  pass the expression inside the brackets into its own
        //  construct_expression_tree() declaration.

        if (expr[i] == '(')
        {

            /* Need to find where the matching ')' is, then create a substring whose first character
             * starts @ i+1 and last character starts @ k-1. Where expression(k) = ')'.
             * Also, 2nd important thing, we need to adjust the current i and j indexes in this current
             * implementation of the function. To properly adjust j, we count the number of operators that
             * are encountered in the brackets. After we call the recursion, we then add this amount to
             * j so that the next node that is configured in this function implementation is the one after
             * the nodes configured by the recursed function. Need to do this to avoid accidentally overriding
             * the configuration by the recursion and messing the node tree up. Secondly, we need to set i
             * to k+1, so that the currently implemented function needs to skip over the bracketed expression
             * and continue scanning the rest of the expression. This is also needed so that we don't copy the
             * operators & operands in the bracketed expression and assign them to the remaining nodes in the
             * node array.
             *
             * For the recursed function call in specific, we need to ensure that the arguments we pass into
             * it are correct and reflect the graphical node tree. More specifically, we automatically set the
             * root address of the recursed function to the 2nd operand address of the previous node (node j-1).
             * We set the node array index to j, and the function expression to the extracted substring.
             * We set the level down one from the previous nodes level. we increase the bracket depth by one.
             * Note: bracket depth is a property of the function, but it is also stored in an attribute of each
             * node so that we can compare between them for precedence calculations.
             * Target operand address is also initially set to, as is always the case, the root address of the
             * recursed function call.
             * same node array is passed in. */

            string expr_substr;
            // TEMPORARY INTEGER USED TO FIND THE MATCHING BRACKET
            int temp_bracket_lvl = 0;

            // USED TO ADVANCE THE NODE ARRAY INDEX APPROPRIATELY
            int temp_operator_ctr = 0;

            // FIRST WE NEED TO FIND WHERE THIS BRACKET TERM ENDS:
            //  STARTING @ i, WE LOOK FOR THE MATCHING )
            int k;
            for (k = i; k < expr_size; k++)

            {
                if (is_operator(expr[k]))
                {
                    temp_operator_ctr++;
                }

                else if (expr[k] == '(')
                {
                    temp_bracket_lvl++;
                }
                else if (expr[k] == ')')
                {
                    temp_bracket_lvl--;
                }
                if (temp_bracket_lvl == 0)
                {
                    expr_substr = expr.substr(i + 1, k - (i + 1)); // EXTRACTED THE BRACKETED SUBSTRING

                    break;
                }
            }

            if (j > node_ary_i)
            {
                target_result_addr = &node_ary[target_result_addr_i].operands[1];
            }

            target_result_addr_i = config_node_ary(
                j + temp_operator_ctr,
                j,
                expr_substr,
                expr_substr.size(),
                target_result_addr,
                this_bracket_dpth + 1);

            if (j == node_ary_i)
            {
                root_addr_i = target_result_addr_i;
            }
            // ADVANCE i FORWARD SO THAT WE DON'T CONFIGURE NODES IN BRACKETS TWICE
            i = k;

            j += temp_operator_ctr; // ADVANCE THE NODE ARRAY INDEX TO POINT TO THE NODE THAT IS DIRECTLY AFTER THE BRACKETED EXPRESSION
        }

        // The node configuration rules for multiplicative (^,*,/) and
        // additive (+,-) operators are slightly different. On top of that,
        // Different actions need to be taken if the operator is the first,
        // in between, or last operator in the function expression. Thus, before
        // node tree configuration occurs, we need to know the type and order
        // of the operator we are currently working with.

        else if (is_mult(expr[i]))
        {
            node_oper_assign(j, expr[i], i, this_bracket_dpth);

            if (j == num_nodes - 1)
            {
                // The final operand will automatically get
                // Assigned to the final operator.

                operand_substr = expr.substr(i + 1, expr_size - (i + 1));
                // Create a function to return the substring without any brackets
                assign_operand(&node_ary[j].operands[1], operand_substr);

                /*=============================================================*/

                if (is_higher_prec(j, target_result_addr_i))
                {

                    // set the result of last node to point to second operand
                    // of target result node
                    // Move the last node down a layer in relation to the target result address node:
                    // Change the target result address to the second operand address of the target result
                    // address node:
                    // Set the last node's result address to the updated target result address:
                    // Need to assign the last two operands (the first between the second last and last operator
                    //  and the second between the last operator and the end of the expression) to the last operator:

                    operand_substr = expr.substr(node_ary[j - 1].get_operator_index() + 1, i - 1 - node_ary[j - 1].get_operator_index());
                    // If we iterate j, then we throw it out of the range of the node array, and we don't
                    // need to.
                    config_node_prop(
                        &node_ary[target_result_addr_i].operands[1],
                        operand_substr,
                        &node_ary[j].operands[0],
                        j);
                    target_result_addr = &node_ary[target_result_addr_i].operands[1];
                }

                if (is_lower_prec(j, target_result_addr_i))
                {

                    // Move the result address of the target result address node to point
                    // to the 1st operand address of the last node:

                    node_ary[target_result_addr_i].set_result(&node_ary[j].operands[0]);

                    // Assign the result address of the last node to point to the target result address:

                    node_ary[j].set_result(target_result_addr);

                    if (node_ary[target_result_addr_i].get_bracket_depth() == node_ary[j].get_bracket_depth())
                    {
                        operand_substr = expr.substr(node_ary[j - 1].get_operator_index() + 1, (i - 1 - (node_ary[j - 1].get_operator_index())));
                        assign_operand(&node_ary[target_result_addr_i].operands[1], operand_substr);
                    }

                    if (target_result_addr == root_addr)
                    {
                        root_addr_i = j;
                    }

                    target_result_addr_i = j;
                }
            }

            if (node_ary_i < j && j < num_nodes - 1)
            {

                if (is_higher_prec(j, target_result_addr_i))
                {

                    operand_substr = expr.substr(node_ary[j - 1].get_operator_index() + 1, (i - 1 - node_ary[j - 1].get_operator_index()));

                    config_node_prop(
                        &node_ary[target_result_addr_i].operands[1],
                        operand_substr,
                        &node_ary[j].operands[0],
                        j);

                    target_result_addr = node_ary[j].get_result();
                    target_result_addr_i = j;
                }

                else if (is_lower_prec(j, target_result_addr_i))
                {

                    node_ary[j].set_result(target_result_addr);

                    if (target_result_addr == root_addr)
                    {
                        root_addr_i = j;
                    }

                    node_ary[target_result_addr_i].set_result(&node_ary[j].operands[0]);

                    if (node_ary[target_result_addr_i].get_bracket_depth() == this_bracket_dpth)
                    {
                        operand_substr = expr.substr(node_ary[j - 1].get_operator_index() + 1, (i - 1 - node_ary[j - 1].get_operator_index()));
                        assign_operand(&node_ary[target_result_addr_i].operands[1], operand_substr);
                    }

                    target_result_addr_i = j;
                }
            }

            if (j == node_ary_i)

            {
                // If this is the very first operator of the expression,
                // then that means the corresponding node is the
                // current ROOT node of the node tree. Thus, we need
                // to assign the root level to this node, the root address
                // to the nodes result address

                // Set result to point to the root address:
                node_ary[j].set_result(root_addr);

                // Assign the first operand to this operator:
                operand_substr = expr.substr(0, (i));
                assign_operand(&node_ary[j].operands[0], operand_substr);
            }

            j += 1;
        }

        else if (is_add(expr[i]))
        {
            node_oper_assign(j, expr[i], i, this_bracket_dpth);

            if (j == num_nodes - 1)
            {

                // The final operand will automatically get
                // Assigned to the final operator.

                operand_substr = expr.substr(i + 1, expr_size - (i + 1));
                assign_operand(&node_ary[j].operands[1], operand_substr);

                /*=============================================================*/

                if (is_higher_prec(j, target_result_addr_i))
                {

                    // set the result of last node to point to second operand
                    // of target result node

                    // Change the target result address to the second operand address of the target result
                    // address node:
                    target_result_addr = &node_ary[target_result_addr_i].operands[1];

                    // Set the last node's result address to the updated target result address:
                    node_ary[j].set_result(target_result_addr);

                    // Need to assign the last two operands (the first between the second last and last operator
                    //  and the second between the last operator and the end of the expression) to the last operator:

                    //==============================================================================//

                    operand_substr = expr.substr(node_ary[j - 1].get_operator_index() + 1, (i - 1 - node_ary[j - 1].get_operator_index()));
                    assign_operand(&node_ary[j].operands[0], operand_substr);
                }

                else if (is_lower_prec(j, target_result_addr_i))
                {
                    // Move the result address of the target result address node to point
                    // to the 1st operand address of the last node:

                    node_ary[root_addr_i].set_result(&node_ary[j].operands[0]);

                    // Assign the result address of the last node to point to the target result address:

                    node_ary[j].set_result(root_addr);

                    if (node_ary[target_result_addr_i].get_bracket_depth() == node_ary[j].get_bracket_depth())
                    {
                        operand_substr = expr.substr(node_ary[j - 1].get_operator_index() + 1, (i - 1 - node_ary[j - 1].get_operator_index()));
                        assign_operand(&node_ary[target_result_addr_i].operands[1], operand_substr);
                    }

                    root_addr_i = j;
                    target_result_addr_i = j;
                    target_result_addr = root_addr;
                }
            }

            if (node_ary_i < j && j < num_nodes - 1)
            {

                if (is_higher_prec(j, target_result_addr_i))
                {

                    node_ary[j].set_result(&node_ary[target_result_addr_i].operands[1]);

                    operand_substr = expr.substr(node_ary[j - 1].get_operator_index() + 1, (i - 1 - node_ary[j - 1].get_operator_index()));
                    assign_operand(&node_ary[j].operands[0], operand_substr);

                    target_result_addr = node_ary[j].get_result();
                    target_result_addr_i = j;
                }

                else if (is_lower_prec(j, target_result_addr_i))
                {

                    node_ary[j].set_result(root_addr);

                    node_ary[root_addr_i].set_result(&node_ary[j].operands[0]);

                    if (node_ary[target_result_addr_i].get_bracket_depth() == this_bracket_dpth)
                    {
                        operand_substr = expr.substr(node_ary[j - 1].get_operator_index() + 1, (i - 1 - node_ary[j - 1].get_operator_index()));
                        assign_operand(&node_ary[target_result_addr_i].operands[1], operand_substr);
                    }

                    root_addr_i = j;
                    target_result_addr_i = j;
                    target_result_addr = node_ary[j].get_result();
                }
            }

            if (j == node_ary_i)
            {

                // If this is the very first operator of the expression,
                // then that means the corresponding node is the
                // current ROOT node of the node tree. Thus, we need
                // to assign the root level to this node, the root address
                // to the nodes result address

                // Set result to point to the root address:
                node_ary[j].set_result(root_addr);

                // Assign the first operand to this operator:
                operand_substr = expr.substr(0, (i));
                assign_operand(&node_ary[j].operands[0], operand_substr);
            }

            j += 1;
        }
    }
    return root_addr_i;
}

/*This function is used to return the result of an operation. I made this to increase
 * the readability of expression_tree_evaluator() and eliminate some code repetition.
 *
 * float operand1: the operand on the left side of the operator
 *
 * float operand2: the operand on the right side of the operator
 *
 * unsigned char node_operator: the operator involved in the current operation.
 *
 * Returns the result of the operation through variable type oper_t, a union
 * between "literal" (type float) and "variable" (type char). This is required
 * since operands are stored in variable type oper_t, and since the result of
 * the operation becomes one of the operands of the next node, the return type
 * must also be oper_t (instead of just float).
 */

/*This function is used to evaluate the user-provided function expression for a particular value
 * of x. It is called multiple times in the main .cpp file to evaluate f(x) over a range of x values.
 *
 * Node *node_ary: the array of nodes populated with constants, variables, and operators,
 * properly configured by construct_expression_tree().
 *
 * int operator_count: the number of nodes (operators) present in the node array (function expression).
 *
 * float x_val: This function is called multiple times to evaluate the function over a range of x values.
 * x_val stores the current value of x used to evaluate the function expression.
 *
 * unsigned char lwst_lyr: stores the lowest node level that the evaluator needs to start at. Used to
 * set operator precedence.
 *
 * Returns the evaluation of f(x) for the current x value, stored in type float.
 */
oper_t node_calc(float operand1, float operand2, unsigned char node_operator)
{

    oper_t return_operand;

    switch (node_operator)
    {

    case 1:
        return_operand.literal = pow(operand1, operand2);
        break;

    case 2:
        return_operand.literal = operand1 * operand2;
        break;

    case 3:
        return_operand.literal = operand1 / operand2;
        break;

    case 4:
        return_operand.literal = operand1 + operand2;
        break;

    case 5:
        return_operand.literal = operand1 - operand2;
        break;

    default:
        return_operand.literal = 0.0f;
        break;
    }

    return return_operand;
}

float Function::expr_tree_evaluator(float x_val)
{

    float y_val = 0;
    oper_t operand1;
    oper_t operand2;
    unsigned char node_operator = 0;

    for (int current_lyr = lwst_lyr; current_lyr >= 0; current_lyr--)
    {

        for (int k = 0; k < node_cnt; k++)
        {

            // Need to check each node if it's layer is the current
            // layer:

            if (node_ary[k].get_layer() == current_lyr)
            {

                operand1 = node_ary[k].operands[0];
                operand2 = node_ary[k].operands[1];

                node_operator = node_ary[k].get_node_operator();

                if (operand1.variable == 'x')
                {
                    operand1.literal = x_val;
                }
                if (operand2.variable == 'x')
                {
                    operand2.literal = x_val;
                }

                if (node_ary[k].get_result() == 0x0)
                {

                    oper_t expression_result = node_calc(operand1.literal, operand2.literal, node_operator);
                    return expression_result.literal;
                }
                else
                {
                    *node_ary[k].get_result() = node_calc(operand1.literal, operand2.literal, node_operator);

                    // Must explicitly set operand.variable to '0', since if not, it sometimes takes on value 120 = 'x'
                    // which breaks the evaluator logic.
                    (*node_ary[k].get_result()).variable = '0';
                }
            }
        }
    }

    // Return the initialized fallback value when no root node was found.
    return y_val;
};

void Function::gen_graph_pnts(int width, int height)
{
    int range_min_index = 0;

    float mW_flt = (float)width;
    float mH_flt = (float)height;

    for (int i = 0; i < val_cnt; i++)
    {
        x_vals[i] = dom_min + (float)i * h;
        // grph_pts[i].x = mW_flt * (x_vals[i] - dom_min) / domain;
        grph_pts[i].x = mW_flt * (x_vals[i] - dom_min) / (dom_max - dom_min);

        if (x_vals[i] == 0)
        {
            grph_y_orign = grph_pts[i].x;
        }

        y_vals[i] = expr_tree_evaluator(x_vals[i]);
        cout << "\ny(" << x_vals[i] << ") = " << y_vals[i];

        if (i == 0)
        {

            range_max = y_vals[0];
            range_min = y_vals[0];
            grph_x_orign = grph_pts[0].x;
        }
        else if (i > 0 && abs(y_vals[i]) < 1e8)
        {

            if (y_vals[i] > range_max)
            {
                range_max = y_vals[i];
            }
            if (y_vals[i] < range_min)
            {
                range_min = y_vals[i];
            }
            if (abs(y_vals[i]) < abs(range_min))
            {
                range_min = y_vals[i];
                range_min_index = i;
            }
        }

        if (i == 0 || i == val_cnt - 1)
        {
            fcn_area += 0.5 * y_vals[i];
        }
        else
        {
            fcn_area += y_vals[i];
        }
    }
    float range = range_max - range_min;
    for (int i = 0; i < val_cnt; i++)
    {
        grph_pts[i].y = mH_flt * (1 - (y_vals[i] - range_min) / (range_max - range_min));
    }

    grph_x_orign = grph_pts[range_min_index].y;

    fcn_area *= h;
}
