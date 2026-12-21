#include <SDL.h>
#include "app.h"


int main(int argc, char *argv[]){
    (void)argc;
    (void)argv;

    AppState state = {0};
    initSDL(&state);

    while(state.running){
        frameStep(&state);
    }

    cleanupSDL(&state);
    
    return 0;
}




