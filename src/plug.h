#ifndef PLUG_H_
#define PLUG_H_

#include <raylib.h>

typedef struct {
	Music music;
} Plug;

typedef void (*Plug_HelloFunc)(void);
typedef void (*Plug_InitFunc)(Plug *);
typedef void (*Plug_ShutdownFunc)(Plug *);
typedef void (*Plug_UpdateFunc)(Plug *);

#endif /* PLUG_H_ */
