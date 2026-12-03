# Musializer - inspired by tsoding's musializer

<img src="images/equalizer.png" alt="a screenshot of the output" />

## References:
- raylib: https://www.raylib.com/

## Building instructions
It's assumed that you are using a *nix based system
First, build raylib as a shared library (currently using raylib 6.0 myself)
```sh
cd thirdparty/raylib/src/
make PLATFORM=PLATFORM_DESKTOP RAYLIB_LIBTYPE=SHARED
cp libraylib.so.600 ../../../bin/
```

Now, compile the project itself
```sh
sh -lc ./build.sh
```

For running it
```sh
LD_LIBRARY_PATH="bin/" bin/musializer <path-to-your-song>
```