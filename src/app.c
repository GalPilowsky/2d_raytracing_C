#include <stdio.h>
#include "app.h"
#include "render.h"
#include "vec2.h"


void initSDL(AppState* state){
    if(SDL_Init(SDL_INIT_VIDEO) < 0){
        printf("Error initializing SDL: %s\n", SDL_GetError());
        exit(1);
    }
    if((state->window = SDL_CreateWindow("Raytracing", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, 0)) == NULL){
        printf("Error creating window: %s\n", SDL_GetError());
        SDL_Quit();
        exit(1);
    }
    
    if((state->renderer = SDL_CreateRenderer(state->window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC)) == NULL){
        printf("Error creating renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(state->window);
        SDL_Quit();
        exit(1);
    }

    state->sun.pos = (Vec2){SUN_X,SUN_Y};
    state->sun.r = SUN_R;

    state->moon.pos = (Vec2){(int)MOON_X, (int)MOON_Y};
    state->moon.r = MOON_R;
    state->moon.velocity = (Vec2){MOON_DX, MOON_DY};

    state->running = 1;
}

void cleanupSDL(AppState* state){
    SDL_DestroyRenderer(state->renderer);
    SDL_DestroyWindow(state->window);
    SDL_Quit();
}


static void doInput(AppState* state){
    SDL_Event event;
    
    while(SDL_PollEvent(&event)){
        switch (event.type) {
            case SDL_QUIT:
                state->running=0;
                break;
            case SDL_MOUSEMOTION:
                if(event.motion.state & SDL_BUTTON_LMASK)
                    state->sun.pos = (Vec2){event.button.x, event.button.y};
                break;

            case SDL_MOUSEBUTTONDOWN:
                if(event.button.button == SDL_BUTTON_LEFT)
                    state->sun.pos = (Vec2){event.button.x, event.button.y};
                break;

            default:
            break;
            
        }
    }
}

static void moveObstacle(Obstacle* ob){
    ob->pos.x+=ob->velocity.x;
    ob->pos.y+=ob->velocity.y;
    double moon_r = ob->r;

    if (ob->velocity.x != 0){
        if (ob->pos.x + moon_r > SCREEN_WIDTH){
            ob->pos.x = SCREEN_WIDTH - ob->r;
            ob->velocity.x = -ob->velocity.x;
        } else if (ob->pos.x - moon_r < 0 ){
            ob->pos.x = ob->r;
            ob->velocity.x = -ob->velocity.x;
        }

    } 
    if (ob->velocity.y != 0){
        if (ob->pos.y + moon_r > SCREEN_HEIGHT){
            ob->pos.y = SCREEN_HEIGHT - ob->r;
            ob->velocity.y = -ob->velocity.y;
        } else if (ob->pos.y - moon_r < 0 ){
            ob->pos.y = ob->r;
            ob->velocity.y = -ob->velocity.y;
        }
    }
}

void frameStep(void* arg){
    AppState* state = arg;
    doInput(state);

    SDL_SetRenderDrawColor(state->renderer, 0, 0, 0, 255);
    SDL_RenderClear(state->renderer);

    
    SDL_SetRenderDrawColor(state->renderer, 255, 234, 0, 255);
    draw_filled_circle(state->renderer, state->sun.pos, state->sun.r);
    
    draw_rays(state->renderer, state->sun.pos, state->moon);
    
    SDL_SetRenderDrawColor(state->renderer, 128, 128, 128, 255);
    draw_filled_circle(state->renderer, state->moon.pos, state->moon.r);


    moveObstacle(&(state->moon));

    SDL_RenderPresent(state->renderer);
}