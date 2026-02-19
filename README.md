You may need to download:

i3ipc-glib-devel
libglib2.0-dev

After that, just run the Makefile and it'll give you the desired executable.

Feel free to improve it and send a pull request, I'd be happy to merge improved code in. With infinite time it'd be nice to rewrite the i3ipc bindings, and this script, to be full POSIX as opposed to glib-specific, but I'm probably not going to get onto that at least for the forseeable future (or unless I get really really bored). Let me know if you do though.

Keep in mind the documentation site for the i3ipc lib seems to be offline and I couldn't find it on archive.org, so the best I could do to work it out was reading the headers and the source. Good luck!

P.S. it's very slightly unstable, i.e. segfaults after a handful of hours of function, but I haven't caught it with valgrind yet. Will update if/when I do :)
