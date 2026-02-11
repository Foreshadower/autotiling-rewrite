#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <i3ipc-glib/i3ipc-glib.h>

#define str_equal(X,Y) (g_strcmp0(X,Y) == 0)

#define safe_i3_command(X, Y, Z) do { \
                                  i3ipc_connection_command(X, Y, Z); \
                                  if (*Z) g_clear_error(Z); \
                              } while(0)


GError* err;
GError** err_pointer;


i3ipcCon* find_parent_recursive(i3ipcCon* con, i3ipcCon* parent, gulong window_id) {

    // If this is the container we're looking for, return its parent
    gulong con_id;
    g_object_get(con, "id", &con_id, NULL);
    if (con_id == window_id)
        return parent;

    // Else, go through child nodes to find it
    const GList* node;
    for (node = i3ipc_con_get_nodes(con); node != NULL; node = node->next) {

        i3ipcCon* child = (i3ipcCon*)node->data;
        i3ipcCon* result = find_parent_recursive(child, con, window_id);
        if (result)
            return result;
    }
    return NULL;
}


void on_window_event(i3ipcConnection* conn, i3ipcWindowEvent* event) {

    printf("\nDEBUG: Window event received! Change type: %s\n", event->change);
    if (!str_equal(event->change, "focus") &&
        !str_equal(event->change, "new") &&
        !str_equal(event->change, "move") &&
        !str_equal(event->change, "close"))
        return;

    i3ipcCon* tree = i3ipc_connection_get_tree(conn, err_pointer);
    if (err) {
        g_error_free(err); // TODO big fat issue here
        return;
    }

    i3ipcCon* win = i3ipc_con_find_focused(tree);
    if (!win) {
        g_object_unref(tree);
        return;
    }

    i3ipcRect* rect = NULL;
    gulong win_id;
    g_object_get(win, "rect", &rect, "id", &win_id, NULL);

    i3ipcCon* parent = find_parent_recursive(tree, NULL, win_id);
    if (!parent || !rect)
        goto cleanup;

    // Get parent properties
    gchar* layout = NULL;
    g_object_get(parent, "layout", &layout, NULL);

    printf("DEBUG: Window ID: %lu, rect: %dx%d (wxh), layout: %s\n", win_id, rect->width, rect->height, layout ? layout : "(null)");

    if (!layout ||
        str_equal(layout, "tabbed") ||
        str_equal(layout, "stacked"))
            goto cleanup;

    if (rect->height > rect->width)
        safe_i3_command(conn, "split v", err_pointer);
    else
        safe_i3_command(conn, "split h", err_pointer);

cleanup:
    if (rect) i3ipc_rect_free(rect);
    g_free(layout);
    g_object_unref(tree);
}


gchar* get_i3_socket_path() {
    return g_strdup(g_getenv("I3SOCK"));
}


int main() {
    err = NULL;
    err_pointer = &err;

    gchar* socket_path = get_i3_socket_path();
    if (!socket_path)
        return 1;

    i3ipcConnection* conn = i3ipc_connection_new(socket_path, err_pointer);
    if (err) {
        g_error_free(err);
        return 2;
    }
    g_signal_connect(conn, "window", G_CALLBACK(on_window_event), NULL);

    i3ipcCommandReply* reply = i3ipc_connection_subscribe(conn, I3IPC_EVENT_WINDOW, err_pointer);
    if (err) {
        g_error_free(err);
        g_object_unref(conn);
        return 3;
    }

    printf("Autotiling started. Listening for window events...\n");
    i3ipc_connection_main(conn);

    if (reply) i3ipc_command_reply_free(reply);
    g_free(socket_path);
    g_object_unref(conn);
}
