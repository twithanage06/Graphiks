#include "framebuffer.hpp"
#include <cstdint>
#include <utility>
#include <cstdlib>

uint16_t framebuffer[SCREEN_HEIGHT][SCREEN_WIDTH];

uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b){
    r = r >> 3;
    g = g >> 2;
    b = b >> 3;
    return static_cast<uint16_t>((r << 11) | (g << 5) | b);
}

void drawPixel(int x, int y, uint16_t colour) {
    if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT) {
        return;   
    }
    framebuffer[y][x] = colour;
}

void fillRect(int x, int y, int w, int h, uint16_t colour){
    for (int i = 0; i<h ; i++){
        int column = y + i;
        for(int j=0; j<w; j++){
            int row = x + j;
            drawPixel(row,column,colour);
        }
    }
}

void drawLine(int x0, int y0, int x1, int y1, uint16_t colour){
    bool steep = false;
    if (std::abs(y1-y0) > std::abs(x1-x0)){
        steep = true;
    }
    if (steep) {
        std::swap(x0,y0);
        std::swap(x1,y1);
    }
    if (x1 < x0){
        std::swap(x0, x1);
        std::swap(y0,y1);
    }

    int step = 0;
    int x = x0;
    int y = y0;
    int dx = x1 - x0;
    int dy = y1 - y0;
    if (std::abs(dy) > std::abs(dx)){
        steep = true;
    }
    if (dy < 0){
        step = -1;
    }
    else {
        step = 1;
    }
    dy = std::abs(dy);
    int D = 2*dy -dx;
    for (int i=0; i<= dx; i++){
        if (steep) {
            drawPixel(y, x, colour);
        } 
        else {
            drawPixel(x, y, colour);
        }
        if (D > 0){
            y += step;            
            D -= 2*dx;
        }
        D += 2*dy;
        x += 1;
        
    }
}

void clearRect(){
    fillRect(0,0,SCREEN_WIDTH,SCREEN_HEIGHT,rgb565(255, 255, 255));
}
