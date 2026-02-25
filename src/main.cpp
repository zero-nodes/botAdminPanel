#include <gtk/gtk.h>

#include <execinfo.h>
#include "MainWindow.h"

static MainWindow *mainWindows = nullptr; 

void activate(GtkApplication *app, gpointer user_data) {
    if (!mainWindows) {
        mainWindows = new MainWindow("./config.kv");
    }
    mainWindows->init(app, user_data);
}

void handler(int sig) {
    void *array[10];
    size_t size;
    
    size = backtrace(array, 10);
    fprintf(stderr, "Error: signal %d:\n", sig);
    backtrace_symbols_fd(array, size, STDERR_FILENO);
    exit(1);
}

int main(int argc, char *argv[])
{
    signal(SIGSEGV, handler);

    GtkApplication *app = gtk_application_new (
        "org.agrotorg.promotionBotAdminPanel", 
        G_APPLICATION_DEFAULT_FLAGS
    );
    
    g_signal_connect(app, "activate", G_CALLBACK(activate), nullptr);

    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    
    if (mainWindows) {
        delete mainWindows;
    }
    
    return status;
}
