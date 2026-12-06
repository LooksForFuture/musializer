#include <assert.h>
#include <complex.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <raylib.h>

#include "plug.h"
#include <dlfcn.h>

#define ARRAY_LEN(xs) sizeof(xs)/sizeof(xs[0])

char *shift_args(int *argc, char ***argv)
{
	assert(*argc > 0);
	char *result = (**argv);
	(*argc) -= 1;
	(*argv) += 1;
	return result;
}

static struct Plug plug = {0};

#ifdef HOTRELOAD
static const char *libplug_file_name = "libplug.so";
static void *libplug = NULL;
#define PLUG_FUNC(name) static name##_sig *name = NULL
#else
#define PLUG_FUNC(name) name##_sig name
#endif
LIST_OF_PLUGS(PLUG_FUNC);
#undef PLUG_FUNC

#ifdef HOTRELOAD
bool reload_plugin(void)
{
	void *symbol = NULL;

	if (libplug != NULL) {
		if (plug_shutdown != NULL) plug_shutdown(&plug);
		dlclose(libplug);
	}
	libplug = dlopen(libplug_file_name, RTLD_NOW);

	if (libplug == NULL) {
		fprintf(stderr, "ERROR: Could not load %s: %s\n",
			libplug_file_name, dlerror());
		return false;
	}

#define PLUG_FUNC(name) \
	symbol = dlsym(libplug, #name); \
	if (symbol == NULL) { \
		fprintf(stderr, "ERROR: Could not find "#name \
			" symbol in %s: %s\n", \
			libplug_file_name, dlerror()); \
		goto error; \
	} \
	memcpy(&name, &symbol, sizeof(name))

	LIST_OF_PLUGS(PLUG_FUNC);
#undef PLUG_FUNC

	/*
	symbol = dlsym(libplug, "plug_init");
	if (symbol == NULL) {
		fprintf(stderr, "ERROR: Could not find plug_init"
			" symbol in %s: %s",
			libplug_file_name, dlerror());
		goto error;
	}
	memcpy(&plug_init, &symbol, sizeof(plug_init));

	symbol = dlsym(libplug, "plug_shutdown");
	if (symbol == NULL) {
		fprintf(stderr, "ERROR: Could not find "
			"plug_shutdown symbol in %s: %s",
			libplug_file_name, dlerror());
		goto error;
	}
	memcpy(&plug_shutdown, &symbol, sizeof(plug_shutdown));

	symbol = dlsym(libplug, "plug_update");
	if (symbol == NULL) {
		fprintf(stderr, "ERROR: Could not find plug_update"
			" symbol in %s: %s",
			libplug_file_name, dlerror());
		goto error;
	}
	memcpy(&plug_update, &symbol, sizeof(plug_update));
	*/

	return true;

error:
	dlclose(libplug);
#define PLUG_FUNC(name) name = false
	LIST_OF_PLUGS(PLUG_FUNC);
#undef PLUG_FUNC
	/*
	plug_hello = false;
	plug_init = false;
	plug_shutdown = false;
	plug_update = false;
	*/
	return false;
}
#else
#define reload_plugin() true
#endif

int main(int argc, char **argv)
{
	char *program = shift_args(&argc, &argv);
	char *file_path = NULL;

	if (argc == 0) {
		fprintf(stderr, "Usage: %s <input>\n", program);
		fprintf(stderr, "ERROR: no input file is provided\n");
		return 1;
	}
	file_path = shift_args(&argc, &argv);

	if (!reload_plugin()) return 1;

	InitWindow(800, 600, "Muzializer");
	SetTargetFPS(60);
	InitAudioDevice();

	plug.music = LoadMusicStream(file_path);
	printf("music.frameCount = %u\n", plug.music.frameCount);
	printf("music.stream.sampleRate = %u\n", plug.music.stream.sampleRate);
	printf("music.stream.sampleSize = %u\n", plug.music.stream.sampleSize);
	printf("music.stream.channels = %u\n", plug.music.stream.channels);

	SetMusicVolume(plug.music, 0.35f);
	PlayMusicStream(plug.music);
	plug_init(&plug);
	while (!WindowShouldClose()) {
		if (IsKeyPressed(KEY_R)) {
			if (!reload_plugin()) return 1;
			plug_init(&plug);
		}

		if (IsKeyPressed(KEY_Q)) {
			SeekMusicStream(plug.music, 0.0f);
		}
		plug_update(&plug);
	}

	return 0;
}
