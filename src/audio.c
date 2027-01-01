#include "audio.h"
#include "SDL_mixer.h"
#include <stdbool.h>
#include <stdio.h>

static const char* SOUND_PATHS[SOUND_COUNT] = {
    [SOUND_SHOOT] = "assets/sounds/player_shoot.ogg",
    [SOUND_HIT] = "assets/sounds/hit.ogg",
    [SOUND_TERRY_QUOTE_ONE] = "assets/sounds/terry_1.ogg",
    [SOUND_TERRY_QUOTE_TWO] = "assets/sounds/terry_2.ogg",
    [SOUND_TERRY_QUOTE_THREE] = "assets/sounds/terry_3.ogg"
};

bool audio_init(AudioManager* audioManager) {
    if (!audioManager) return false;
     
    audioManager->sfx_volume = MIX_MAX_VOLUME;
    audioManager->sfx_enabled = true;

    for (size_t i = 0; i < SOUND_COUNT; i++) {
        audioManager->sounds[i].chunk = NULL;
        audioManager->sounds[i].type = (SoundEffect)i;
        audioManager->sounds[i].loaded = false;
    }

    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        fprintf(stderr, "SDL_mixer Error: %s\n", Mix_GetError());
        return false;
    }

    return true;
}

bool audio_load(AudioManager *audioManager) {
    if (!audioManager) return false;

    for (size_t i = 0; i < SOUND_COUNT; i++) {
        Mix_Chunk* chunk = Mix_LoadWAV(SOUND_PATHS[i]); 
    if (!chunk) {
        fprintf(stderr, "Nepodarilo se nacist %s: %s \n",SOUND_PATHS[i], Mix_GetError());
        return false;
    }

    audioManager->sounds[i].chunk = chunk;
    audioManager->sounds[i].loaded = true;
    audioManager->sounds[i].type = i;

    Mix_VolumeChunk(audioManager->sounds[SOUND_SHOOT].chunk, audioManager->sfx_volume);

    }
    return true;
}

void audio_play_sound(AudioManager* audioManager, SoundEffect sound) {
    if (!audioManager || !audioManager->sfx_enabled) return;

    if (sound < 0 || sound >= SOUND_COUNT) return;
    if (!audioManager->sounds[sound].loaded || !audioManager->sounds[sound].chunk) return;

    if (Mix_PlayChannel(-1, audioManager->sounds[sound].chunk, 0) == -1) {
        fprintf(stderr, "Chyba pri prehravani zvuku: %s\n", Mix_GetError());
    }
}
