#include <SDL2/SDL.h>
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_stdinc.h>
#include <SDL2/SDL_surface.h>
#include <SDL2/SDL_video.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
  if (SDL_Init(SDL_INIT_VIDEO) != 0) {
    printf("SDL_Init error: %s\n", SDL_GetError());
    return 1;
  }
  FILE *in = stdin;
  char *ps = calloc(1000, sizeof(char));
  // read first line
  fgets(ps, 1000, in);
  // read the second line
  fgets(ps, 1000, in);
  char *dim = calloc(1000, sizeof(char));
  // gets dimensions
  fgets(dim, 1000, in);
  // read the max-color line
  fgets(ps, 1000, in);
  free(ps);

  int width = -1;
  int height = -1;
  sscanf(dim, "%d %d\n", &width, &height);
  printf("width=%d,height=%d\n", width, height);
  free(dim);
  SDL_Window *w =
      SDL_CreateWindow("SDL2 Window", SDL_WINDOWPOS_CENTERED,
                       SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_SHOWN);

  if (!w) {
    printf("SDL_CreateWindow error: %s\n", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  bool running = true;
  SDL_Event e;

  while (running) {
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_QUIT)
        running = false;
      if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE)
        running = false;
    }

    SDL_Surface *psurface = SDL_GetWindowSurface(w);

    SDL_Rect pixel = (SDL_Rect){0, 0, 1, 1};
    Uint32 color = 0;
    for (int y = 0; y < height; y++) {
      for (int x = 0; x < width; x++) {
        Uint8 r, g, b;
        r = (char)getchar();
        g = (char)getchar();
        b = (char)getchar();
        color = SDL_MapRGB(psurface->format, r, g, b);
        pixel.x = x;
        pixel.y = y;
        SDL_FillRect(psurface, &pixel, color);
      }
    }
    SDL_UpdateWindowSurface(w);
  }

  SDL_DestroyWindow(w);
  SDL_Quit();
  return 0;
}
