#pragma once
#include "SDL3/SDL.h"
#include <iostream>
#include "Function.h"

struct SDL_Instance
{
    char expr_bin[256] = {0};

    SDL_Window *mWindow;
    SDL_Renderer *mRenderer;
    SDL_Rect mInputBox;
    SDL_Event event;

    int mW;

    int mH;

    Function *fcn_ary;
    unsigned char fcn_cnt;

    const bool *mKeystate;

    bool mRunning;

    bool fcn_cnt_step = false;
    bool fcn_inp_step = false;
    bool main_menu_step = true;
    char8_t hello;
    const char *title_0 = "████  ████  ███   ███  █  █  ████  ███  ████";
    const char *title_1 = "█  █  █  █  █  █   █   ██ █  █  █   █   █";
    const char *title_2 = "█  █  ███   █  █   █   █ ██  ████   █   ███";
    const char *title_3 = "█  █  █  █  █  █   █   █  █  █  █   █   █";
    const char *title_4 = "████  █  █  ███   ███  █  █  █  █   █   ████";
    const char *subtitle = "A function graphing application    -   v0.1";

    const int title_utf8_siz = 8 * 44;
    int title_x_offs;
    int title_y_offs;

    const int subtitle_utf8_siz = 8 * strlen(subtitle);
    int subtitle_x_offs;
    int subtitle_y_offs;

    const char *option_1 = "[1]                           Plot Functions";
    const char *option_2 = "[2]            Solve a Differential Equation";
    const char *option_3 = "[3]                                 Settings";
    const char *option_4 = "[4]                         Exit Application";

    SDL_FRect option1_rect;
    SDL_FRect option2_rect;
    SDL_FRect option3_rect;
    SDL_FRect option4_rect;

    int option1_x;
    int option1_y;

    int option2_x;
    int option2_y;

    int option3_x;
    int option3_y;

    int option4_x;
    int option4_y;

    /*option1_rect.x = subtitle_x_offs - 8;
    option1_rect.y = 0.45 * mH;
    option1_rect.w = subtitle_utf8_siz + 16;
    option1_rect.h = 24;

    option2_rect.x = option1_rect.x;
    option2_rect.y = option1_rect.y + 40;
    option2_rect.w = option1_rect.w;
    option2_rect.h = option1_rect.h;

    option3_rect.x = option1_rect.x;
    option3_rect.y = option2_rect.y + 40;
    option3_rect.w = option1_rect.w;
    option3_rect.h = option1_rect.h;

    option4_rect.x = option1_rect.x;
    option4_rect.y = option3_rect.y + 40;
    option4_rect.w = option1_rect.w;
    option4_rect.h = option1_rect.h;*/

    unsigned char rndr_scl;

    // void Main_Loop();

    // Function for storing SDL3 Logic used in function input. Returns the size of the inputted expression.

    void Qry_Fcn_Cnt();

    void Qry_Fcns();

    void Main_Menu();

    // Function for storing user input after function has been entered

    void Window_Input();

    // Function for updating logic
    void Update();

    // Function for writing to window
    void Render(SDL_FPoint *points, int ary_size, int x_org, int y_org);

    // void Tick();

    SDL_Instance(const char *title, int w, int h, unsigned char rndr_scl);

    ~SDL_Instance();
};