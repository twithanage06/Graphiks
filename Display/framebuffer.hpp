#pragma once
#include <cstdint>

constexpr int SCREEN_WIDTH = 320;
constexpr int SCREEN_HEIGHT = 240;

extern uint16_t framebuffer[SCREEN_HEIGHT][SCREEN_WIDTH];
uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b);
void drawPixel(int x, int y, uint16_t colour);
void fillRect(int x, int y, int w, int h, uint16_t colour);
void drawLine(int x0, int y0, int x1, int y1, uint16_t colour);
void drawChar(int x, int y, char c, uint16_t colour, uint16_t bg);
void drawText(int x, int y, const char* text, uint16_t colour, uint16_t bg);
void clearScreen(const uint16_t bg_colour);