#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>

#include <vector>
#include <string>
#include <cstdlib>
#include <stdexcept>

#include "Jumpscare.h"

static SDL_Window* window = NULL;
static SDL_Renderer* renderer = NULL;

int screen_w, screen_h;

MIX_Mixer* gMixer = NULL;
MIX_Track* gTrack = NULL;

Jumpscare* jumpscare;

Uint64 prevTime = 0;
double frame = 0.0;

void do_cli_arguments(int argc, char *argv[]) {
    if(argc <= 0) return;

    for(int i = 1; i < argc; i += 2) {
        std::string flag(argv[i]);
        if(flag == "-c" && i + 1 < argc) { // trigger chance
            std::string arg(argv[i+1]); 
            int chance;
            try {
                chance = std::stoi(arg);
            }
            catch(std::invalid_argument const& ex) {
                SDL_Log("-c: Invalid chance (has to be a number), program stopped");
                return SDL_APP_SUCCESS;
            }

            if(chance > 0)
                jumpscare->setChance(chance);
            else {
                SDL_Log("-c: Invalid chance (has to be 1 or bigger), program stopped");
                return SDL_APP_SUCCESS;
            }
        }
        else if(flag == "-g" && i + 1 < argc) { // set gain
            std::string arg(argv[i+1]);
            float gain;
            try {
                gain = std::stof(arg);
            }
            catch(std::invalid_argument const& ex) {
                SDL_Log("-g: Invalid gain (has to be a number), program stopped");
                return SDL_APP_SUCCESS;
            }

            if(gain >= 0.0f)
                MIX_SetMixerGain(gMixer, gain);
            else {
                SDL_Log("-g: Invalid gain (has to be positive), program stopped");
                return SDL_APP_SUCCESS;
            }
        }
        else if(flag == "-h") { // print help
            SDL_Log("Flags:\n"
                    "-h: Prints this message.\n"
                    "-c <chance>: Set the chance for the jumpscare to trigger. Chance is calculated as 1/<chance>, checked once per second. (default: 5000)\n"
                    "-g <gain>: Set the audio gain for the jumpscare sound. A gain value of 0.0 is silence, 1.0 is the default and bigger values will make the sound louder. Note that high gain values will make the sound distorted and extremely, extremely loud, so be careful with this setting. (default: 1.0)"
                    );
            return SDL_APP_SUCCESS;
        }
        else {
            SDL_Log("Option %s not recognised or is missing argument(s), program stopped", argv[i]);
            return SDL_APP_SUCCESS;
        }
    }
}

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]) {
    SDL_SetAppMetadata("Foxy Jumpscare", "1.0", "com.exfabian.foxy-jumpscare");

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_DisplayID* displays = SDL_GetDisplays(NULL);
    const SDL_DisplayMode* dm = SDL_GetCurrentDisplayMode(displays[0]); // todo: change what monitor the jumpscare appears on
    screen_w = dm->w;
    screen_h = dm->h;

    if (!SDL_CreateWindowAndRenderer("boo", screen_w, screen_h, SDL_WINDOW_RESIZABLE | SDL_WINDOW_TRANSPARENT | SDL_WINDOW_ALWAYS_ON_TOP | SDL_WINDOW_BORDERLESS, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderLogicalPresentation(renderer, screen_w, screen_h, SDL_LOGICAL_PRESENTATION_STRETCH);
    SDL_HideWindow(window);

    if(!MIX_Init()) {
        SDL_Log("SDL_mixer could not initialize! SDL_mixer Error: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    gMixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
    if(!gMixer){
        SDL_Log("SDL_mixer could not create mixer! SDL_mixer Error: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    jumpscare = new Jumpscare;

    char *path = NULL;
    
    SDL_asprintf(&path, "%sres/foxyjumpscare.gif", SDL_GetBasePath());

    SDL_AppResult res;
    res = jumpscare->setTextures(renderer, path);
    if(res) return res;

    gTrack = MIX_CreateTrack(gMixer);
    if(!gTrack){
        SDL_Log("Failed to create sound effect track! SDL_mixer Error: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_asprintf(&path, "%sres/jumpsound.wav", SDL_GetBasePath());
    res = jumpscare->setAudio(gMixer, path);
    if(res) return res;

    // cli arguments
    do_cli_arguments(argc, argv);

    SDL_free(path);

    SDL_RenderClear(renderer);

    return SDL_APP_CONTINUE;
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }
    return SDL_APP_CONTINUE;
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate) {
    float dt = (SDL_GetTicks() - prevTime) / 1000.0;
    if(dt > 0.033) dt = 0.033;
    prevTime = SDL_GetTicks();

    SDL_RenderClear(renderer);
    
    jumpscare->iterate(window, renderer, gTrack, dt);

    SDL_RenderPresent(renderer);

    SDL_Delay(1); // need to give GPU some time to breathe, otherwise usage will spike to 100%

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
    MIX_DestroyTrack(gTrack);
    MIX_DestroyMixer(gMixer);
    MIX_Quit();

    // the window and renderer are handled for us
}