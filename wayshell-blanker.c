#include <gtk/gtk.h>
#include <gtk4-layer-shell.h>

static void on_activate(GtkApplication *app, gpointer data) {
    GtkWindow *win = GTK_WINDOW(gtk_application_window_new(app));

    gtk_layer_init_for_window(win);
    gtk_layer_set_layer(win, GTK_LAYER_SHELL_LAYER_OVERLAY);
    gtk_layer_set_exclusive_zone(win, -1);
    gtk_layer_set_anchor(win, GTK_LAYER_SHELL_EDGE_TOP, TRUE);
    gtk_layer_set_anchor(win, GTK_LAYER_SHELL_EDGE_BOTTOM, TRUE);
    gtk_layer_set_anchor(win, GTK_LAYER_SHELL_EDGE_LEFT, TRUE);
    gtk_layer_set_anchor(win, GTK_LAYER_SHELL_EDGE_RIGHT, TRUE);
    gtk_layer_set_keyboard_mode(win, GTK_LAYER_SHELL_KEYBOARD_MODE_ON_DEMAND);

    GtkCssProvider *css = gtk_css_provider_new();
    gtk_css_provider_load_from_string(css, "* { background-color: black; }");
    gtk_style_context_add_provider_for_display(
        gdk_display_get_default(),
        GTK_STYLE_PROVIDER(css),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION
    );

    GtkEventController *key = gtk_event_controller_key_new();
    g_signal_connect_swapped(key, "key-pressed", G_CALLBACK(g_application_quit), app);
    gtk_widget_add_controller(GTK_WIDGET(win), key);

    GtkGesture *click = gtk_gesture_click_new();
    g_signal_connect_swapped(click, "pressed", G_CALLBACK(g_application_quit), app);
    gtk_widget_add_controller(GTK_WIDGET(win), GTK_EVENT_CONTROLLER(click));

    GtkEventController *motion = gtk_event_controller_motion_new();
    g_signal_connect_swapped(motion, "motion", G_CALLBACK(g_application_quit), app);
    gtk_widget_add_controller(GTK_WIDGET(win), motion);

    gtk_widget_set_cursor(GTK_WIDGET(win), gdk_cursor_new_from_name("none", NULL));

    gtk_window_present(win);
}

int main(int argc, char **argv) {
    /* GTK4 renamed the "ngl" renderer to "gl"; translate it here so we don't
     * emit a spurious warning if the user has GSK_RENDERER=ngl in their env. */
    if (g_strcmp0(g_getenv("GSK_RENDERER"), "ngl") == 0)
        g_setenv("GSK_RENDERER", "gl", TRUE);

    GtkApplication *app = gtk_application_new("com.local.blanker", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}
