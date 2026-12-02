#include "framebuffer.hpp"
#include <SDL3/SDL.h>


int main(){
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

    SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB565, SDL_TEXTUREACCESS_STREAMING, SCREEN_WIDTH, SCREEN_HEIGHT);
    if (texture == nullptr) {
        SDL_Log("Texture failed: %s", SDL_GetError());
        return 1;
    }
    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

    for (int x=0; x<SCREEN_WIDTH; x++){
        for (int y=0; y<SCREEN_HEIGHT; y++){
            framebuffer[y][x] = 0xF800;
        }
    }

    bool running = true;
    while (running){
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }
    }


    return 0;


}