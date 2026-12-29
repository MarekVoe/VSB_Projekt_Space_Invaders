#include "audio.h"
#include "SDL_mixer.h"
#include <stdbool.h>
#include <stdio.h>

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

    Mix_Chunk* shoot_chunk = Mix_LoadWAV("assets/sounds/player_shoot.ogg");
    if (!shoot_chunk) {
        fprintf(stderr, "Nepodarilo se nacist player_shoot.ogg: %s \n", Mix_GetError());
        return false;
    }

    audioManager->sounds[SOUND_SHOOT].chunk = shoot_chunk;
    audioManager->sounds[SOUND_SHOOT].loaded = true;

    Mix_VolumeChunk(audioManager->sounds[SOUND_SHOOT].chunk, audioManager->sfx_volume);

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
