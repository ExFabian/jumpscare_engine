#include "Jumpscare.h"

Jumpscare::~Jumpscare() {
    std::vector<SDL_Texture*>::iterator it;
    for(it = textures.begin(); it != textures.end(); it++)
        SDL_DestroyTexture(*it);
    
    MIX_DestroyAudio(sound);
}

SDL_AppResult Jumpscare::setTextures(SDL_Renderer* renderer, char* file_path) {
    IMG_Animation *anim = IMG_LoadAnimation(file_path);
    if (!anim) {
        SDL_Log("Couldn't load gif: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    for(int i = 0; i < anim->count; i++) {
        textures.push_back(SDL_CreateTextureFromSurface(renderer, anim->frames[i]));
        if (!textures[i]) {
            SDL_Log("Couldn't create static texture: %s", SDL_GetError());
            return SDL_APP_FAILURE;
        }
    }

    IMG_FreeAnimation(anim);

    return SDL_APP_CONTINUE;
}

SDL_AppResult Jumpscare::setAudio(MIX_Mixer* mixer, char* file_path) {
    sound = MIX_LoadAudio(mixer, file_path, true);
    if(!sound) {
        SDL_Log("Unable to load scratch sound! SDL_mixer error: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    return SDL_APP_CONTINUE;
}

void Jumpscare::iterate(SDL_Window* window, SDL_Renderer* renderer, MIX_Track* track, float dt) {
    if(!active) {
        Uint64 now = SDL_GetTicks();
        if(now - past >= 1000) { // a second has passed, roll the dice
            if(SDL_rand(chance) == chance - 1) {
                active = true;
                frame = 0.0;
                MIX_SetTrackAudio(track, sound);
                MIX_PlayTrack(track, 0);
                SDL_ShowWindow(window);
            }
            past = now; 
        }       
    }
    else {
        if((size_t)frame < textures.size() - 1) {
            frame += speed * dt;
            SDL_RenderTexture(renderer, textures[(int)frame], NULL, NULL);
        }
        else { 
            active = false;
            SDL_HideWindow(window);
            SDL_SetWindowFocusable(window, true);
            past = SDL_GetTicks();
        }
    }
}

void Jumpscare::setChance(int chance) {
    this->chance = chance;
}