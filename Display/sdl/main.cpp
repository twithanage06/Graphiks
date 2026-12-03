#include "framebuffer.hpp"
#include "parser.hpp"
#include "evaluator.hpp"
#include "tokeniser.hpp"

#include <cstdio>
#include <string>
#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include <cstdint>
#include <iostream>

double calculate(const string& equation){
        vector<Token> tokens = tokenise(equation);
        Parser parser(tokens);
        auto tree = parser.parse();
        return evaluator(*tree);
}

void formatAnswer(double value, char* out, int out_size) {
    snprintf(out, out_size, "%g", value);
}

int calc_col(const int length){
    int window_buffer = 10;
    return SCREEN_WIDTH-window_buffer-(length*6);
}
int main(){
    const int PITCH = SCREEN_WIDTH * sizeof(uint16_t);
    uint16_t bg_colour = rgb565(255,255,255);
    uint16_t font_colour = rgb565(0,0,0);
    int const buffer_size = 64;
    char input[buffer_size] = "";
    int length = 0;
    const int margin = 4;
    const int line_h = 12;
    const int row_h = line_h + 3;
    const int area = SCREEN_HEIGHT - margin * 2 - row_h;
    uint16_t divider_colour = rgb565(200, 200, 200);
    const int max_history = 50;
    char history_expr[max_history][buffer_size];
    char history_result[max_history][buffer_size];
    int history_count = 0;
    int scroll = 0;
    int first = 0;

    if (!SDL_Init(SDL_INIT_VIDEO)){
        SDL_Log("Init Failed: %s", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("My Window", SCREEN_WIDTH*3, SCREEN_HEIGHT*3, 0);
    if (window == nullptr) {
        SDL_Log("Window failed: %s", SDL_GetError());
        return 1;
    }
    SDL_StartTextInput(window);

    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
    if (renderer == nullptr) {
        SDL_Log("Renderer failed: %s", SDL_GetError());
        return 1;
    }
    SDL_SetRenderVSync(renderer, 1);

    SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB565, SDL_TEXTUREACCESS_STREAMING, SCREEN_WIDTH, SCREEN_HEIGHT);
    if (texture == nullptr) {
        SDL_Log("Texture failed: %s", SDL_GetError());
        return 1;
    }
    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);
    fillRect(0,0,SCREEN_WIDTH,SCREEN_HEIGHT,bg_colour);
    bool running = true;
    while (running){
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
            if (event.type == SDL_EVENT_TEXT_INPUT){
                if (length < buffer_size-1){
                    input[length] = event.text.text[0];
                    length++;
                    input[length] = '\0'; 
                }
            }
            else if (event.type == SDL_EVENT_KEY_DOWN){
                if (event.key.key == SDLK_BACKSPACE){
                    if (length > 0){
                        length--;
                        input[length] = '\0';
                    }
                }
                if (event.key.key == SDLK_RETURN && length > 0){
                    snprintf(history_expr[history_count], buffer_size, "%s", input);
                    try{
                        double value = calculate(input);
                        formatAnswer(value, history_result[history_count], buffer_size);
                    }
                    catch (const exception& e) {
                        snprintf(history_result[history_count], buffer_size, "%s", e.what());
                    }
                    history_count++;
                    scroll = 0;
                    length = 0;
                    input[0] = '\0';
                }
            }
        }
        clearScreen(bg_colour);

        int y = margin;
        for (int i = 0; i < history_count; i++){
            drawText(margin, y, history_expr[i], font_colour, bg_colour);
            drawText(calc_col(strlen(history_result[i])), y, history_result[i], font_colour, bg_colour);
            y += row_h;
            drawLine(0, y - 2, SCREEN_WIDTH - 1, y - 2, divider_colour);
        }

        drawText(margin, y, input, font_colour, bg_colour);
        SDL_UpdateTexture(texture, nullptr, framebuffer, PITCH);
        SDL_RenderTexture(renderer, texture, nullptr, nullptr);
        SDL_RenderPresent(renderer);
    }


    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}