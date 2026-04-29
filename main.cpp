#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

constexpr int WIDTH = 800;
constexpr int HEIGHT = 600;

int main(int argc, char* argv[])
{
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window* window = SDL_CreateWindow("SDL3 Test", WIDTH, HEIGHT, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

    SDL_Surface* surface = IMG_Load("C:/Users/HP/Desktop/PAU courses/200L/2/CSC 212/SDL_Base_Project/png-transparent-benjamin-netanyahu-iran-israel-prime-minister-likud-politics-people-news-business-thumbnail.png");
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);

    float centerX = WIDTH / 2.0f;  
    float centerY = HEIGHT / 2.0f;  

    float size = 100.0f;
    float half = size / 2.0f;
    float offset = 180.0f; 

    SDL_FRect top{ centerX - half, centerY - offset - half, size, size };
    SDL_FRect bottom{ centerX - half, centerY + offset - half, size, size };
    SDL_FRect left{ centerX - offset - half, centerY - half, size, size };
    SDL_FRect right{ centerX + offset - half, centerY - half, size, size };
    SDL_Event event;

    bool running = true;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) running = false;
            if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE) running = false;
        }

        SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255);
        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, texture, nullptr, &top);
        SDL_RenderTexture(renderer, texture, nullptr, &bottom);
        SDL_RenderTexture(renderer, texture, nullptr, &right);
        SDL_RenderTexture(renderer, texture, nullptr, &left);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}