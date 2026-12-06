#ifndef PLUG_H_
#define PLUG_H_

#include <raylib.h>

struct Plug {
	Music music;
};

typedef void (plug_hello_sig)(void);
typedef void (plug_init_sig)(struct Plug *);
typedef void (plug_shutdown_sig)(struct Plug *);
typedef void (plug_update_sig)(struct Plug *);

#define LIST_OF_PLUGS(F) \
	F(plug_hello); \
	F(plug_init); \
	F(plug_shutdown); \
	F(plug_update)

/*
struct PlugInterface {
	void (*hello)(void);
	void (*init)(struct Plug *);
	void (*shutdown)(struct Plug *);
	void (*update)(struct Plug *);
};

typedef PlugInterface (*plug_register_fp)(void);
*/

#endif /* PLUG_H_ */
