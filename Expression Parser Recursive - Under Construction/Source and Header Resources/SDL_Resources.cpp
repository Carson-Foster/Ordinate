#include "Node.h"
#include "SDL_Resources.h"
#include "Function.h"

// Constructor
SDL_Instance::SDL_Instance(const char *title, int w, int h, unsigned char render_scl)
{

    mRunning = true;

    fcn_cnt_step = true;

    fcn_inp_step = false;

    mKeystate = SDL_GetKeyboardState(nullptr);

    SDL_Init(SDL_INIT_VIDEO);

    mWindow = SDL_CreateWindow(title, w, h, SDL_WINDOW_RESIZABLE | SDL_WINDOW_INPUT_FOCUS);

    mRenderer = SDL_CreateRenderer(mWindow, NULL);

    mW = w;

    mH = h;

    fcn_cnt = 0;

    rndr_scl = render_scl;

    mInputBox = {mW / 4, mH / 4, mW * 3 / 8, mH * 3 / 8};

    title_x_offs = (mW - title_utf8_siz) / 2;
    title_y_offs = 0.08 * mH;

    subtitle_x_offs = (mW - subtitle_utf8_siz) / 2;
    subtitle_y_offs = title_y_offs + 8 * 7;

    option1_rect = {subtitle_x_offs - 16, 0.45 * mH, subtitle_utf8_siz + 16, 24};
    option2_rect = {subtitle_x_offs - 16, 0.45 * mH + 40, subtitle_utf8_siz + 16, 24};
    option3_rect = {subtitle_x_offs - 16, 0.45 * mH + 80, subtitle_utf8_siz + 16, 24};
    option4_rect = {subtitle_x_offs - 16, 0.45 * mH + 120, subtitle_utf8_siz + 16, 24};

    option1_x = option1_rect.x + 8;
    option1_y = option1_rect.y + 8;

    option2_x = option2_rect.x + 8;
    option2_y = option2_rect.y + 8;

    option3_x = option3_rect.x + 8;
    option3_y = option3_rect.y + 8;

    option4_x = option4_rect.x + 8;
    option4_y = option4_rect.y + 8;
}

// Destructor
SDL_Instance::~SDL_Instance()
{
    SDL_Quit();
}

void SDL_Instance::Qry_Fcn_Cnt()
{
    // Used to display user entry

    char fcn_cnt_str[2] = {0, '\0'};
    const char *cntQuery = "Number of Functions (between 1 and 9):";
    const char size_cntQuery = strlen(cntQuery);

    while (fcn_cnt_step)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                fcn_cnt_step = false;
                fcn_inp_step = false;
                mRunning = false;

                SDL_Quit();
            }
            if (event.type == SDL_EVENT_KEY_DOWN)
            {

                if (event.key.key == SDLK_RETURN)
                {
                    fcn_cnt = fcn_cnt_str[0] - '0';
                    fcn_cnt_step = false;
                    fcn_inp_step = true;
                }
                else if (event.key.key == SDLK_BACKSPACE)
                {
                    fcn_cnt_str[0] = 0;
                }
                else if (event.key.key == SDLK_1 || event.key.key == SDLK_KP_1)
                {
                    fcn_cnt_str[0] = '1';
                }
                else if (event.key.key == SDLK_2 || event.key.key == SDLK_KP_2)
                {
                    fcn_cnt_str[0] = '2';
                }
                else if (event.key.key == SDLK_3 || event.key.key == SDLK_KP_3)
                {
                    fcn_cnt_str[0] = '3';
                }
                else if (event.key.key == SDLK_4 || event.key.key == SDLK_KP_4)
                {
                    fcn_cnt_str[0] = '4';
                }
                else if (event.key.key == SDLK_5 || event.key.key == SDLK_KP_5)
                {
                    fcn_cnt_str[0] = '5';
                }
                else if (event.key.key == SDLK_6 || event.key.key == SDLK_KP_6)
                {
                    fcn_cnt_str[0] = '6';
                }
                else if (event.key.key == SDLK_7 || event.key.key == SDLK_KP_7)
                {
                    fcn_cnt_str[0] = '7';
                }
                else if (event.key.key == SDLK_8 || event.key.key == SDLK_KP_8)
                {
                    fcn_cnt_str[0] = '8';
                }
                else if (event.key.key == SDLK_9 || event.key.key == SDLK_KP_9)
                {
                    fcn_cnt_str[0] = '9';
                }
            }

            // Need to add animation update in this section
            SDL_SetRenderDrawColor(mRenderer, 0x0f, 0x0f, 0x0f, 0xFF);
            SDL_RenderClear(mRenderer);

            SDL_SetRenderScale(mRenderer, rndr_scl, rndr_scl);
            SDL_SetRenderDrawColor(mRenderer, 0xf1, 0xff, 0x8d, 0xff);

            SDL_RenderDebugText(mRenderer, title_x_offs, title_y_offs, title_0);
            SDL_RenderDebugText(mRenderer, title_x_offs, title_y_offs + 8, title_1);
            SDL_RenderDebugText(mRenderer, title_x_offs, title_y_offs + 16, title_2);
            SDL_RenderDebugText(mRenderer, title_x_offs, title_y_offs + 24, title_3);
            SDL_RenderDebugText(mRenderer, title_x_offs, title_y_offs + 32, title_4);
            SDL_RenderDebugText(mRenderer, subtitle_x_offs, subtitle_y_offs, subtitle);

            SDL_SetRenderDrawColor(mRenderer, 0xd0, 0xd0, 0xd0, 0xff);

            SDL_RenderDebugText(mRenderer, title_x_offs, mH / 2, option_1);
            SDL_RenderDebugText(mRenderer, title_x_offs, mH / 2 + 24, option_2);

            SDL_RenderDebugText(mRenderer, mInputBox.x / rndr_scl, mInputBox.y / rndr_scl, cntQuery);
            SDL_RenderDebugText(mRenderer, mInputBox.x / rndr_scl + 8 * size_cntQuery, mInputBox.y / rndr_scl, fcn_cnt_str);

            if (fcn_cnt_str[0] == '0')
            {
                SDL_RenderDebugText(mRenderer, mInputBox.x / rndr_scl, mInputBox.y / rndr_scl + 8,
                                    "Function count cannot be 0. Please enter a number between 1 and 9.");
            }

            SDL_RenderPresent(mRenderer);
        }
    }
}

void SDL_Instance::Qry_Fcns() // char expr[1024], unsigned char *oper_cnt)

{
    // Local index tracking num. functions entered:
    char i = 0;
    char i_char = '0';
    const char *fcnQuery = "f(x) = ";
    const char size_fcnQuery = strlen(fcnQuery);
    int title_x_offs = (mW - 76 * 8) / 2;

    SDL_StartTextInput(mWindow);

    while (fcn_inp_step)
    {
        while (SDL_PollEvent(&event))
        {

            if (event.type == SDL_EVENT_KEY_DOWN)
            {

                if (event.key.key == SDLK_RETURN)
                {
                    if (i < fcn_cnt - 1)
                    {
                        i += 1;
                        i_char += 1;
                        mInputBox.y += 8;
                        // Update the screen, save the entered function into the function array
                    }
                    else
                    {
                        SDL_SetRenderDrawColor(mRenderer, 0x11, 0x11, 0x11, 0xFF);
                        SDL_RenderClear(mRenderer);
                        fcn_inp_step = false;
                        break;
                    }
                }

                if (event.key.key == SDLK_BACKSPACE)
                {

                    if (fcn_ary[i].expr_cnt > 0)
                    {
                        fcn_ary[i].expr_cnt -= 1;
                    }

                    if (is_operator(fcn_ary[i].fcn_expr[fcn_ary[i].expr_cnt])) // expr_cnt should start @ 0
                    {
                        fcn_ary[i].node_cnt -= 1;
                    }
                    fcn_ary[i].fcn_expr[fcn_ary[i].expr_cnt] = 0;
                }
            }
            else if (event.type == SDL_EVENT_TEXT_INPUT)
            {
                SDL_strlcat(fcn_ary[i].fcn_expr, event.text.text, 256);
                fcn_ary[i].expr_cnt++;
                cout << fcn_ary[i].expr_cnt;
                if (is_operator(*event.text.text))
                {
                    fcn_ary[i].node_cnt += 1;
                }
            }

            // Need to add animation update in this section
            SDL_SetRenderDrawColor(mRenderer, 0x11, 0x11, 0x11, 0xFF);
            SDL_RenderClear(mRenderer);

            SDL_SetRenderScale(mRenderer, rndr_scl, rndr_scl);
            SDL_SetRenderDrawColor(mRenderer, 0xFF, 0xFF, 0xFF, 0xFF);

            // i + 30 returns the character equivalent of the number:

            SDL_RenderDebugText(mRenderer, mInputBox.x / rndr_scl, mInputBox.y / rndr_scl, fcnQuery);
            SDL_RenderDebugText(mRenderer, (mInputBox.x / rndr_scl) + 8 * size_fcnQuery, mInputBox.y / rndr_scl, fcn_ary[i].fcn_expr);

            SDL_RenderPresent(mRenderer);
        }
    }
}

void SDL_Instance::Render(SDL_FPoint *points, int ary_size, int x_org, int y_org)
{
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_EVENT_QUIT)
        {
            mRunning = false;
        }
    }

    SDL_SetRenderScale(mRenderer, 1, 1);
    SDL_SetRenderDrawColor(mRenderer, 0x11, 0x11, 0x11, 0xFF);
    SDL_RenderClear(mRenderer);

    SDL_SetRenderDrawColor(mRenderer, 0xFF, 0xFF, 0xFF, 0xFF);
    SDL_RenderPoints(mRenderer, points, ary_size);

    SDL_RenderDebugText(mRenderer, y_org, 0.5 * mH, "0");

    SDL_RenderLine(mRenderer, y_org, 0.0, y_org, mH);
    SDL_RenderLine(mRenderer, 0.0, x_org, points[ary_size - 1].x, x_org);

    SDL_RenderPresent(mRenderer);
}

void SDL_Instance::Main_Menu()
{

    while (SDL_PollEvent(&event))
    {
        // Need to add animation update in this section
        SDL_SetRenderDrawColor(mRenderer, 0x0f, 0x0f, 0x0f, 0xFF);
        SDL_RenderClear(mRenderer);

        SDL_SetRenderDrawColor(mRenderer, 0xd5, 0xd5, 0xd5, 0xff);

        SDL_SetRenderDrawColor(mRenderer, 0xf1, 0xff, 0x8d, 0xff);

        SDL_RenderDebugText(mRenderer, title_x_offs, title_y_offs, title_0);
        SDL_RenderDebugText(mRenderer, title_x_offs, title_y_offs + 8, title_1);
        SDL_RenderDebugText(mRenderer, title_x_offs, title_y_offs + 16, title_2);
        SDL_RenderDebugText(mRenderer, title_x_offs, title_y_offs + 24, title_3);
        SDL_RenderDebugText(mRenderer, title_x_offs, title_y_offs + 32, title_4);

        SDL_RenderDebugText(mRenderer, subtitle_x_offs, subtitle_y_offs, subtitle);

        SDL_SetRenderDrawColor(mRenderer, 0x8a, 0x8a, 0x8a, 0xff);
        SDL_RenderDebugText(mRenderer, option1_x, option1_y, option_1);
        SDL_RenderDebugText(mRenderer, option2_x, option2_y, option_2);
        SDL_RenderDebugText(mRenderer, option3_x, option3_y, option_3);
        SDL_RenderDebugText(mRenderer, option4_x, option4_y, option_4);

        SDL_SetRenderDrawColor(mRenderer, 0xd0, 0xd0, 0xd0, 0xff);

        if (event.type == SDL_EVENT_MOUSE_MOTION)
        {
            // cout << " x = " << event.motion.x << ", y = " << event.motion.y << endl;
            if ((event.motion.x > option1_rect.x && event.motion.x < option1_rect.x + option1_rect.w) &&
                (event.motion.y > option1_rect.y && event.motion.y < option1_rect.y + option1_rect.h))
            {
                SDL_RenderDebugText(mRenderer, option1_x, option1_y, option_1);
            }
            else if ((event.motion.x > option2_rect.x && event.motion.x < option2_rect.x + option2_rect.w) &&
                     (event.motion.y > option2_rect.y && event.motion.y < option2_rect.y + option2_rect.h))
            {
                SDL_RenderDebugText(mRenderer, option2_x, option2_y, option_2);
            }
            else if ((event.motion.x > option3_rect.x && event.motion.x < option3_rect.x + option3_rect.w) &&
                     (event.motion.y > option3_rect.y && event.motion.y < option3_rect.y + option3_rect.h))
            {
                SDL_RenderDebugText(mRenderer, option3_x, option3_y, option_3);
            }
            else if ((event.motion.x > option4_rect.x && event.motion.x < option4_rect.x + option4_rect.w) &&
                     (event.motion.y > option4_rect.y && event.motion.y < option4_rect.y + option4_rect.h))
            {
                SDL_RenderDebugText(mRenderer, option4_x, option4_y, option_4);
            }
        }
        else if (event.type == SDL_EVENT_QUIT)
        {
            fcn_cnt_step = false;
            fcn_inp_step = false;
            mRunning = false;

            SDL_Quit();
        }
        SDL_RenderPresent(mRenderer);
    }
}