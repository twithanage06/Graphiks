#include "framebuffer.hpp"
#include <SDL3/SDL.h>


int main(){
    const int PITCH = SCREEN_WIDTH * sizeof(uint16_t);
    if (!SDL_Init(SDL_INIT_VIDEO)){
        SDL_Log("Init Failed: %s", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("My Window", SCREEN_WIDTH*3, SCREEN_HEIGHT*3, 0);
    if (window == nullptr) {
        SDL_Log("Window failed: %s", SDL_GetError());
        return 1;
    }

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
    drawText(10, 10, "30@ + 2 * ( 8 / 2 ) ^ 3 - a", rgb565(255, 255, 255));
    bool running = true;
    while (running){
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }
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