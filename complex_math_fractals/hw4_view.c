#include "hw4.h"

#include <SDL/SDL.h>
#include <stdbool.h>

#define SCREEN_W (640)
#define SCREEN_H (480)

#define MOVE (0.2)
#define SCALE (0.6)

void draw_frame(SDL_Surface *, double, double, double);

int main(int argc, char **argv) {

  SDL_Init(SDL_INIT_VIDEO);

  SDL_Surface *screen = SDL_SetVideoMode(SCREEN_W, SCREEN_H, 32, SDL_SWSURFACE);

  int quit = 0;
  double x = 0, y = 0, w = 3;
  while (!quit) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_QUIT) {
        quit = 1;
      }
      if (e.type == SDL_KEYDOWN) {
        switch (e.key.keysym.sym) {
          case SDLK_w:
            y += MOVE * w;
            break;
          case SDLK_s:
            y -= MOVE * w;
            break;
          case SDLK_d:
            x += MOVE * w;
            break;
          case SDLK_a:
            x -= MOVE * w;
            break;
          case SDLK_q:
            w /= SCALE;
            break;
          case SDLK_e:
            w *= SCALE;
            break;
          default:
            /* ignore */
            break;
        }
      }
    }

    draw_frame(screen, x, y, w);
  }

  SDL_Quit();

  return 0;
}

void draw_frame(SDL_Surface *screen, double cx, double cy, double w) {
  SDL_LockSurface(screen);

  Uint32 *pixels = screen->pixels;

  for (int i = 0; i < screen->h; i++) {
    for (int j = 0; j < screen->w; j++) {
      double x = cx + w * (j - screen->w / 2.0) / screen->w;
      double y = cy - w * (i - screen->h / 2.0) / screen->w;
      int m = mandelbrot((complex_t){x, y});
      if (m == MAX_MANDELBROT) {
        pixels[i * screen->w + j] = SDL_MapRGB(screen->format, 0, 0, 0);
      }
      else {
        int b = m;
        Uint8 c[3] = {0};
        int s = m / (256 / 3);
        if (s > 2) {
          s = 2;
        }
        m = m % (256 / 3) * 3;
        c[s] = (255 - m) * 3 * b / 255;
        c[(s + 1) % 3] = m * b / 255;
        pixels[i * screen->w + j] =
            SDL_MapRGB(screen->format, c[0], c[1], c[2]);
      }
    }
  }

  SDL_UnlockSurface(screen);

  SDL_UpdateRect(screen, 0, 0, screen->w, screen->h);
}
