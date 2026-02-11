all:
	gcc -o autotiling-rewrite autotiling.c -Ofast pkg-config --cflags --libs i3ipc-glib-1.0)-pthread -I/usr/include/json-glib-1.0 -I/usr/include/libmount -I/usr/include/blkid -I/usr/include/glib-2.0 -I/usr/lib64/glib-2.0/include -li3ipc-glib-1.0 -lgobject-2.0 -lglib-2.0
