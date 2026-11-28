/*  $$$$$$\                  $$\ $$\                      $$\                                 $$$$$$\        $$\    */
/* $$  __$$\                 $$ |\__|                     $$ |                               $$$ __$$\     $$$$ |   */
/* $$ /  $$ | $$$$$$\   $$$$$$$ |$$\ $$$$$$$\   $$$$$$\ $$$$$$\    $$$$$$\        $$\    $$\ $$$$\ $$ |    \_$$ |   */
/* $$ |  $$ |$$  __$$\ $$  __$$ |$$ |$$  __$$\  \____$$\\_$$  _|  $$  __$$\       \$$\  $$  |$$\$$\$$ |      $$ |   */
/* $$ |  $$ |$$ |  \__|$$ /  $$ |$$ |$$ |  $$ | $$$$$$$ | $$ |    $$$$$$$$ |       \$$\$$  / $$ \$$$$ |      $$ |   */
/* $$ |  $$ |$$ |      $$ |  $$ |$$ |$$ |  $$ |$$  __$$ | $$ |$$\ $$   ____|        \$$$  /  $$ |\$$$ |      $$ |   */
/*  $$$$$$  |$$ |      \$$$$$$$ |$$ |$$ |  $$ |\$$$$$$$ | \$$$$  |\$$$$$$$\          \$  /   \$$$$$$  /$$\ $$$$$$\  */
/*  \______/ \__|       \_______|\__|\__|  \__| \_______|  \____/  \_______|          \_/     \______/ \__|\______| */

#include <iostream>
#include "Node.h"
#include "SDL_Resources.h"

using namespace std;

float X_MAX = 5, X_MIN = 0, h = 0.05;

unsigned char operator_count = 0;

int main(int argc, char *argv[])
{

    const char *title = "Ordinate";
    SDL_Instance instance(title, 960, 480, 1);

    // instance.Qry_Fcn_Cnt();

    // instance.fcn_ary = new Function[instance.fcn_cnt];

    // instance.Qry_Fcns();

    /*for (int i = 0; i < instance.fcn_cnt; i++)
    {
        instance.fcn_ary[i].init_fcn(X_MIN, X_MAX, h);
        int num_nodes = instance.fcn_ary[i].node_cnt;
        instance.fcn_ary[i].root_node_i = instance.fcn_ary[i].config_node_ary(instance.fcn_ary[i].node_cnt, 0, instance.fcn_ary[i].fcn_expr, instance.fcn_ary[i].expr_cnt, nullptr, 0);
        instance.fcn_ary[i].assign_layers(instance.fcn_ary[i].root_node_i, 0);
        instance.fcn_ary[i].gen_graph_pnts(instance.mW, instance.mH);
    }
    */
    cout << instance.mH * 0.45;
    while (instance.mRunning == true)
    {
        instance.Main_Menu();
        // instance.Window_Input();
        // instance.Update();
        // instance.Render(points, ary_size, x_org, y_org);
    }

    for (int i = 0; i < instance.fcn_cnt; i++)
    {
        delete[] instance.fcn_ary[i].node_ary;
        delete[] instance.fcn_ary[i].x_vals;
        delete[] instance.fcn_ary[i].y_vals;
        delete[] instance.fcn_ary[i].grph_pts;
    }
    delete[] instance.fcn_ary;

    return 0;
}
