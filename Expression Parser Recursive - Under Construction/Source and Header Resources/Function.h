#pragma once
#include "Node.h"
#include "SDL3/SDL.h"
using namespace std;

struct Function
{

    // Attributes:
    char fcn_expr[256] = {0};
    unsigned char expr_cnt = 0;
    Node *node_ary;
    unsigned char node_cnt = 0;
    unsigned char root_node_i = 0;
    unsigned char lwst_lyr = 0;

    float *x_vals;
    float *y_vals;
    SDL_FPoint *grph_pts;
    unsigned char val_cnt;
    float grph_x_orign;
    float grph_y_orign;

    float fcn_area;

    float dom_min;
    float dom_max;
    float h;

    float range_min;
    float range_max;
    // Methods:

    void init_fcn(float dmin, float dmax, float stp_sz);
    bool is_higher_prec(int j, int target_result_addr_i);
    bool is_lower_prec(int j, int target_result_addr_i);

    int config_node_ary(int num_nodes, int node_ary_i, string expr, unsigned char expr_sz, oper_t *root_addr, unsigned char bracket_dpth);

    void config_node_prop(oper_t *targ_node_result_addr, string oprnd_substr, oper_t *operand, int targ_i);

    void node_oper_assign(int j, char oper, int expr_i, int brckt_dpth);

    void gen_graph_pnts(int w, int h);

    float expr_tree_evaluator(float x_val);

    void assign_layers(unsigned char root_j, unsigned char root_lvl);
};

bool is_operator(char exp_char);

void assign_operand(oper_t *operand, string expr);

// void config_tree_low_prec(Node *node_array, string oprnd_substr, int j, int targ_addr_i, int i);
