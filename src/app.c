#include <math.h>
#include <stdio.h>
#include "app.h"
#include "render.h"
#include "vec2.h"
#include <math.h>

static void init_obstacles(AppState* state);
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

    state->sun.pos = (Vec2){SCREEN_WIDTH/2.0,SCREEN_HEIGHT/2.0};
    state->sun.r = SUN_R;

    state->obstacles_count = 5;
    init_obstacles(state);
    state->running = 1;
}

void init_obstacles(AppState* state){
    for(int i = 0; i < state->obstacles_count; ++i){
        Obstacle obs;
        obs.type = MOTION_ORBIT;
        obs.r = MOON_R;
        obs.velocity = (Vec2){0.0,0.0};
        
        double half_h = (double)SCREEN_HEIGHT/2;
        double half_w = (double)SCREEN_WIDTH/2;

        double step = half_h / ((state->obstacles_count)+1);
        
        obs.orbit_ry = step*(i+1);

        obs.orbit_rx = obs.orbit_ry*1.6;
        obs.angle = M_PI/2.0;

        obs.pos = (Vec2){half_w + cos(obs.angle)*obs.orbit_rx, half_h + sin(obs.angle)*obs.orbit_ry};
        obs.angular_speed = 0.02 /(i+1);

        state->obstacles[i] = obs;
    }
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
    if(ob->type == MOTION_BOUNCE){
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
    }else if (ob->type == MOTION_ORBIT) {
            ob->angle += ob->angular_speed;
            ob->pos.x = SCREEN_WIDTH/2.0 + ob->orbit_rx*cos(ob->angle);
            ob->pos.y = SCREEN_HEIGHT/2.0 + ob->orbit_ry*sin(ob->angle);
        }
   
}

void frameStep(void* arg){
    AppState* state = arg;
    doInput(state);

    SDL_SetRenderDrawColor(state->renderer, 0, 0, 0, 255);
    SDL_RenderClear(state->renderer);

    
    SDL_SetRenderDrawColor(state->renderer, 255, 234, 0, 255);
    draw_filled_circle(state->renderer, state->sun.pos, state->sun.r);
    
    draw_rays(state->renderer, state->sun.pos, state->obstacles, state->obstacles_count);
    SDL_SetRenderDrawColor(state->renderer, 128, 128, 128, 255);

    for(int i = 0; i < state->obstacles_count; ++i){

        
        draw_filled_circle(state->renderer, state->obstacles[i].pos, state->obstacles[i].r);
    
    
        moveObstacle(&state->obstacles[i]);

    }

    SDL_RenderPresent(state->renderer);
}