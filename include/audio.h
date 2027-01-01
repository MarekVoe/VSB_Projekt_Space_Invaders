#ifndef AUDIO_HEADER_H
#define AUDIO_HEADER_H
#include <SDL2/SDL_mixer.h>
#include <stdbool.h>

typedef enum {
    SOUND_SHOOT,
    SOUND_HIT,
    SOUND_TERRY_QUOTE_ONE,
    SOUND_TERRY_QUOTE_TWO,
    SOUND_TERRY_QUOTE_THREE,
    SOUND_COUNT
} SoundEffect;

typedef struct {
    Mix_Chunk* chunk;
    SoundEffect type;
    bool loaded;
} Sound;

typedef struct {
    Sound sounds[SOUND_COUNT];
    int sfx_volume;
    bool sfx_enabled;
} AudioManager;

bool audio_init(AudioManager* audioManager);
bool audio_load(AudioManager* audioManager);

void audio_play_sound(AudioManager* udioManager, SoundEffect sound);

#endif
