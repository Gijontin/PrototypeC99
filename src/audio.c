#include "audio.h"

Sound monch;
Sound bomb_explosion;
Sound pop;

void audio_Init(){

    InitAudioDevice();

    // monch = LoadSound("C:/Users/Admin/Projects/Prototype_C99/assets/monch.wav");
    // bomb_explosion = LoadSound("C:/Users/Admin/Projects/Prototype_C99/assets/bomb.mp3");
    // pop = LoadSound("C:/Users/Admin/Projects/Prototype_C99/assets/pop.mp3");

    //relative paths instead...
    monch = LoadSound("assets/monch.wav");
    bomb_explosion = LoadSound("assets/bomb.mp3");
    pop = LoadSound("assets/pop.mp3");
}
void audio_DeInit() {

    UnloadSound(monch);
    CloseAudioDevice();
}
void audio_playSoundPitchVariation(Sound sound) {
    //Between 90% to 110% pitch difference
    float pitch = GetRandomValue(0.80f, 1.20f);
    
    SetSoundPitch(sound, pitch);
    PlaySound(sound);
}