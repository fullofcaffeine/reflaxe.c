/*
 * Prints each audio call that Caxecraft's adapter makes, then does the call.
 *
 * C is needed here because the test must stand between generated C and the real
 * Raylib functions. The runner compiles the generated program so that it calls the
 * observed_* names below. Raylib itself is unchanged. This file holds no game rule.
 *
 * This file stays for good: a test of the call order needs a stand-in with C names.
 *
 * One answer is changed: a file named refused.wav comes back as an invalid sound
 * that still owns a buffer. Raylib gives such a value for a file without samples.
 */
#include <stdio.h>
#include <string.h>
#include "raylib.h"

void observed_InitAudioDevice(void);
void observed_CloseAudioDevice(void);
void observed_SetMasterVolume(float volume);
Sound observed_LoadSound(const char *path);
void observed_UnloadSound(Sound sound);
void observed_PlaySound(Sound sound);
void observed_SetSoundVolume(Sound sound, float volume);

void observed_InitAudioDevice(void)
{
	(void)puts("call: open device");
	InitAudioDevice();
}

void observed_CloseAudioDevice(void)
{
	(void)puts("call: close device");
	CloseAudioDevice();
}

void observed_SetMasterVolume(float volume)
{
	(void)printf("call: master volume %.2f\n", (double)volume);
	SetMasterVolume(volume);
}

Sound observed_LoadSound(const char *path)
{
	Sound sound = LoadSound(path);
	(void)printf("call: load %s\n", path);
	if (strstr(path, "refused.wav") != NULL)
		sound.frameCount = 0;
	return sound;
}

void observed_UnloadSound(Sound sound)
{
	(void)printf("call: unload %s\n", sound.stream.buffer != NULL ? "buffer" : "nothing");
	UnloadSound(sound);
}

void observed_PlaySound(Sound sound)
{
	(void)puts("call: play");
	PlaySound(sound);
}

void observed_SetSoundVolume(Sound sound, float volume)
{
	(void)printf("call: sound volume %.2f\n", (double)volume);
	SetSoundVolume(sound, volume);
}
