#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdbool.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 800

static const int screen_width = SCREEN_WIDTH;
static const int screen_height = SCREEN_HEIGHT;

/* Application window being rendered to*/
static SDL_Window *window = NULL;

/* Surface contained by the window */
static SDL_Surface *screen_surface = NULL;

static bool app_init();

static void app_close();

/**
 * app_init() - Initializes SDL and creates window.
 *
 * Return: true if SDL is initialized and window is created,
 * false otherwise.
 */
static bool app_init() {
  bool success = true;

  if (SDL_Init(SDL_INIT_VIDEO) == false) {
    SDL_Log("SDL could not initialize! SDL error: %s\n", SDL_GetError());
    success = false;
  } else {
    if ((window = SDL_CreateWindow("home", screen_width, screen_height, 0)) ==
        NULL) {
      SDL_Log("Window could not be created! SDL error: %s\n", SDL_GetError());
      success = false;
    } else {
      screen_surface = SDL_GetWindowSurface(window);
    }
  }

  return success;
}

/**
 * app_close() - Frees media and shuts down SDL
 */
static void app_close() {
  SDL_DestroyWindow(window);
  window = NULL;
  screen_surface = NULL;

  SDL_Quit();
}

int main(void) {
  int exit_code = 0;

  if (app_init() == false) {
    SDL_Log("Unable to initialize program!\n");
    exit_code = 1;
  } else {
    bool quit = false;

    SDL_Event e;
    SDL_zero(e);

    while (quit == false) {
      while (SDL_PollEvent(&e)) {
        if (e.type == SDL_EVENT_QUIT) {
          quit = true;
        }
      }

      SDL_FillSurfaceRect(screen_surface, NULL,
                          SDL_MapSurfaceRGB(screen_surface, 0xFF, 0xFF, 0xFF));
      SDL_UpdateWindowSurface(window);
    }

    app_close();

    return exit_code;
  }

  return exit_code;
}
