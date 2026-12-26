/*
 * Generated ABI probe for the precise raylib 6.0 audio slice.
 * Authority: scripts/raylib/audio_binding.py and dbc56a87da87d973a9c5baa4e7438a9d20121d28.
 * It takes function addresses only. It never opens an audio device.
 */
#include <stdio.h>
#include "raylib.h"

_Static_assert(sizeof(Sound) == 40U, "Sound size drifted");
_Static_assert(_Alignof(Sound) == 8U, "Sound alignment drifted");

static void hxc_check_raylib_audio_signatures(void);

static void
hxc_check_raylib_audio_signatures(void)
{
    void (*const hxc_signature_CloseAudioDevice)(void) = &CloseAudioDevice;
    void (*const hxc_signature_InitAudioDevice)(void) = &InitAudioDevice;
    bool (*const hxc_signature_IsAudioDeviceReady)(void) = &IsAudioDeviceReady;
    bool (*const hxc_signature_IsSoundPlaying)(Sound) = &IsSoundPlaying;
    bool (*const hxc_signature_IsSoundValid)(Sound) = &IsSoundValid;
    Sound (*const hxc_signature_LoadSound)(const char *) = &LoadSound;
    void (*const hxc_signature_PlaySound)(Sound) = &PlaySound;
    void (*const hxc_signature_SetMasterVolume)(float) = &SetMasterVolume;
    void (*const hxc_signature_SetSoundPitch)(Sound, float) = &SetSoundPitch;
    void (*const hxc_signature_SetSoundVolume)(Sound, float) = &SetSoundVolume;
    void (*const hxc_signature_UnloadSound)(Sound) = &UnloadSound;

    (void)hxc_signature_CloseAudioDevice;
    (void)hxc_signature_InitAudioDevice;
    (void)hxc_signature_IsAudioDeviceReady;
    (void)hxc_signature_IsSoundPlaying;
    (void)hxc_signature_IsSoundValid;
    (void)hxc_signature_LoadSound;
    (void)hxc_signature_PlaySound;
    (void)hxc_signature_SetMasterVolume;
    (void)hxc_signature_SetSoundPitch;
    (void)hxc_signature_SetSoundVolume;
    (void)hxc_signature_UnloadSound;
}

int
main(void)
{
    hxc_check_raylib_audio_signatures();
    (void)puts("raylib-audio-abi: OK");
    return 0;
}
