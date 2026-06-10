#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>

// Window dimensions
const int WIN_W = 1024;
const int WIN_H = 600;

// Wall color (warm beige)
const SDL_Color WALL_COLOR   = {210, 190, 160, 255};
// Frame outer color (dark wood)
const SDL_Color FRAME_OUTER  = {60,  35,  10,  255};
// Frame inner (lighter wood)
const SDL_Color FRAME_INNER  = {110, 70,  30,  255};
// Frame mat (cream)
const SDL_Color FRAME_MAT    = {240, 235, 220, 255};

void drawRect(SDL_Renderer* r, SDL_Rect rect, SDL_Color c) {
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
    SDL_RenderFillRect(r, &rect);
}

void drawFrame(SDL_Renderer* r, SDL_Texture* tex, int x, int y, int w, int h) {
    int border  = 18;
    int mat     = 12;

    // Outer frame
    SDL_Rect outer = {x, y, w, h};
    drawRect(r, outer, FRAME_OUTER);

    // Inner frame border
    SDL_Rect inner = {x + border, y + border, w - 2*border, h - 2*border};
    drawRect(r, inner, FRAME_INNER);

    // Mat
    SDL_Rect matRect = {x + border + 4, y + border + 4,
                        w - 2*(border+4), h - 2*(border+4)};
    drawRect(r, matRect, FRAME_MAT);

    // Image area
    SDL_Rect imgRect = {x + border + mat, y + border + mat,
                        w - 2*(border+mat), h - 2*(border+mat)};

    if (tex) {
        SDL_RenderCopy(r, tex, NULL, &imgRect);
    } else {
        // Placeholder: dark rectangle if no image loaded
        SDL_SetRenderDrawColor(r, 40, 40, 60, 255);
        SDL_RenderFillRect(r, &imgRect);
    }

    // Hanging wire detail (two lines from top center to upper corners)
    SDL_SetRenderDrawColor(r, 80, 80, 80, 255);
    int cx = x + w / 2;
    int ty = y + 8;
    SDL_RenderDrawLine(r, cx, ty, x + 30, y - 20);
    SDL_RenderDrawLine(r, cx, ty, x + w - 30, y - 20);
}

SDL_Texture* loadTexture(SDL_Renderer* r, const char* path) {
    SDL_Texture* tex = IMG_LoadTexture(r, path);
    if (!tex) {
        printf("Warning: could not load %s — %s\n", path, IMG_GetError());
    }
    return tex;
}

int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL init error: %s\n", SDL_GetError());
        return 1;
    }
    if (!(IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG))) {
        printf("SDL_image init error: %s\n", IMG_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Window*   window   = SDL_CreateWindow("Gallery Wall",
                                SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                WIN_W, WIN_H, SDL_WINDOW_SHOWN);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1,
                                SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    // Load scene images — place rendered PNGs next to this binary
    // blender_scene.png  = your nature Blender render
    // opengl_scene.png   = screenshot of OpenGL hexprism
    SDL_Texture* blenderTex = loadTexture(renderer, "blender_scene.png");
    SDL_Texture* openglTex  = loadTexture(renderer, "opengl_scene.png");

    int running = 1;
    SDL_Event e;

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = 0;
            if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE) running = 0;
        }

        // Draw wall background
        SDL_SetRenderDrawColor(renderer,
            WALL_COLOR.r, WALL_COLOR.g, WALL_COLOR.b, WALL_COLOR.a);
        SDL_RenderClear(renderer);

        // Subtle baseboard
        SDL_Rect baseboard = {0, WIN_H - 30, WIN_W, 30};
        SDL_SetRenderDrawColor(renderer, 180, 160, 130, 255);
        SDL_RenderFillRect(renderer, &baseboard);

        // Two frames hanging on the wall
        // Frame 1 (left): Blender nature scene
        drawFrame(renderer, blenderTex, 100, 80, 370, 420);

        // Frame 2 (right): OpenGL hexprism
        drawFrame(renderer, openglTex, 554, 80, 370, 420);

        SDL_RenderPresent(renderer);
    }

    if (blenderTex) SDL_DestroyTexture(blenderTex);
    if (openglTex)  SDL_DestroyTexture(openglTex);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
    return 0;
}
