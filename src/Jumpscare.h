#ifndef JUMPSCARE_H
#define JUMPSCARE_H

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>

#include <vector>

class Jumpscare {
    private:
        std::vector<SDL_Texture*> textures;
        MIX_Audio* sound = NULL;
        double frame = 0.0;
        double speed = 20.0;
        int chance = 5000;
        bool active = false;
        Uint64 past = 0;
    
    public:
        ~Jumpscare();
        SDL_AppResult setTextures(SDL_Renderer* renderer, char* file_path);
        SDL_AppResult setAudio(MIX_Mixer* mixer, char* file_path);
        void iterate(SDL_Window* window, SDL_Renderer* renderer, MIX_Track* track, float dt);

        void setChance(int chance);
};

#endif