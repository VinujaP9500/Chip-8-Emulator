#include <stdio.h>
#include <stdbool.h>
#include <SDL2/SDL.h>
#include "chip8.h"
#include <time.h>

// Define window configuration
const int SCALE = 15; // Multiply Chip-8 screen size by 15
const int WINDOW_WIDTH = 64 * SCALE;
const int WINDOW_HEIGHT = 32 * SCALE;

int map_key(SDL_Keycode key) {
    switch (key) {
        case SDLK_1: return 0x1; case SDLK_2: return 0x2; case SDLK_3: return 0x3; case SDLK_4: return 0xC;
        case SDLK_q: return 0x4; case SDLK_w: return 0x5; case SDLK_e: return 0x6; case SDLK_r: return 0xD;
        case SDLK_a: return 0x7; case SDLK_s: return 0x8; case SDLK_d: return 0x9; case SDLK_f: return 0xE;
        case SDLK_z: return 0xA; case SDLK_x: return 0x0; case SDLK_c: return 0xB; case SDLK_v: return 0xF;
        default: return -1;
    }
}

int main(int argc, char **argv) {
    // 1. Standard initialization checks
    if (argc < 2) {
        printf("Usage: %s <path_to_ROM>\n", argv[0]);
        return 1;
    }

    Chip8 cpu;
    chip8_init(&cpu);

    if (!chip8_load_rom(&cpu, argv[1])) {
        return 1;
    }

    // 2. Initialize SDL Video Subsystem
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL Initialization Error: %s\n", SDL_GetError());
        return 1;
    }

    // 3. Create the Window
    SDL_Window *window = SDL_CreateWindow(
        "Chip-8 Emulator",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH, WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN
    );

    if (!window) {
        printf("Window Creation Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    // 4. Create the Renderer
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    
    // 5. Create the Texture
    SDL_Texture *texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_STREAMING,
        64, 32
    );

    // 6. The Main Game Loop
    bool quit = false;
    SDL_Event event;

    printf("\n--- Window Running. Close the window to stop. ---\n");

    srand(time(NULL));

    while (!quit) {
        // Look out for OS events
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                quit = true;
            }
	    else if (event.type == SDL_KEYDOWN || event.type == SDL_KEYUP) {
                int key_index = map_key(event.key.keysym.sym);
                if (key_index != -1) {
                    cpu.keypad[key_index] = (event.type == SDL_KEYDOWN) ? 1 : 0;
                }
            }
        }

        // Update the screen canvas with the CPU's display array
        // Takes the 64x32 display buffer and uploaded to the graphics card texture
        SDL_UpdateTexture(texture, NULL, cpu.display, 64 * sizeof(uint32_t));

        // Clear the renderer
        SDL_RenderClear(renderer);
        
        // Insert updated canvas onto the window
        SDL_RenderCopy(renderer, texture, NULL, NULL);
        
        // Present finished frame to the user
        SDL_RenderPresent(renderer);

        // Add a delay
        SDL_Delay(16);

	// Run 60 CPU cycles per frame
        for (int i = 0; i < 60; i++) {
            chip8_cycle(&cpu);
        }

        // Tick down the 60Hz timers once per frame
        if (cpu.delay_timer > 0) {
            cpu.delay_timer--;
        }
        if (cpu.sound_timer > 0) {
            cpu.sound_timer--;
        }
    }

    // 7. Clean up memory when user closes the window
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    printf("Emulator is shut down.\n");
    return 0;
}
