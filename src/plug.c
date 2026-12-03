#include "plug.h"

#include <assert.h>
#include <complex.h>
#include <math.h>
#include <stdio.h>

#define N (1<<14)

static float in[N];
static float complex out[N];
static float max_amp = 0.0f;

typedef struct {
	float left;
	float right;
} Frame;

void fft(float *in, size_t stride, float complex *out, size_t n) {
	assert(n > 0);

	if (n == 1) {
		out[0] = in[0];
		return;
	}

	fft(in, stride * 2, out, n/2);
	fft(in + stride, stride * 2, out + n/2, n/2);

	for (size_t k = 0; k < n/2; k++) {
		float t = (float)k/n;
		float complex v = cexp(-2 * I * PI * t) * out[k + n/2];
		float complex e = out[k];
		out[k] = e + v;
		out[k + n/2] = e -v;
	}
}

float amp(float complex z)
{
	float a = fabsf(crealf(z));
	float b = fabsf(cimagf(z));
	if (a < b) return b;
	return a;
}

void callback(void *bufferData, unsigned int frames)
{
	if (frames > N) frames = N;

	Frame *fs = bufferData;
	for (size_t i = 0; i < frames; i++) {
		in[i] = fs[i].left;
	}
}

void plug_hello(void)
{
	printf("Plug says Hello\n");
}

void plug_init(Plug *plug)
{
	printf("music.frameCount = %u\n", plug->music.frameCount);
	printf("music.stream.sampleRate = %u\n", plug->music.stream.sampleRate);
	printf("music.stream.sampleSize = %u\n", plug->music.stream.sampleSize);
	printf("music.stream.channels = %u\n", plug->music.stream.channels);
	assert(plug->music.stream.sampleSize == 32);
	assert(plug->music.stream.channels == 2);
	AttachAudioStreamProcessor(plug->music.stream, callback);
}

void plug_shutdown(Plug *plug)
{
	DetachAudioStreamProcessor(plug->music.stream, callback);
}

void plug_update(Plug *plug)
{
	UpdateMusicStream(plug->music);

	if (IsKeyPressed(KEY_SPACE)) {
		if (IsMusicStreamPlaying(plug->music))
			PauseMusicStream(plug->music);
		else ResumeMusicStream(plug->music);
	} else if (IsKeyPressed(KEY_LEFT)) {
		SeekMusicStream(plug->music,
				GetMusicTimePlayed(plug->music) - 5);
	} else if (IsKeyPressed(KEY_RIGHT)) {
		SeekMusicStream(plug->music,
				GetMusicTimePlayed(plug->music) + 5);
	}

	BeginDrawing();
	ClearBackground(CLITERAL(Color){0x18, 0x18, 0x18, 0xFF});

	fft(in, 1, out, N);

	max_amp = 0.0f;
	for (size_t i = 0; i < N; i++) {
		float a = amp(out[i]);
		if (max_amp < a) max_amp = a;
	}

	size_t m = 0;
	float step = 1.05946309436f;
	for (float f = 20.0f; (size_t)f < N; f *= step) {
		m++;
	}

	int w = GetRenderWidth(), h = GetRenderHeight();
	float cell_width = (float)w/m;
	m = 0;
	for (float f = 20.0f; (size_t)f < N; f *= step) {
		if (max_amp == 0.0f) break;
		float f1 = f * step;
		float a = 0.0f;
		for (size_t q = (size_t)f; q < N && q < (size_t)f1; q++) {
			a += amp(out[q]);
		}
		a /= (size_t)f1 - (size_t)f + 1;
		float t = a/max_amp;
		DrawRectangle(m * cell_width, h/2 - h/2*t,
			      cell_width, h/2 * t, GREEN);
		m++;
	}

	EndDrawing();
}
