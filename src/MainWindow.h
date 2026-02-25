#pragma once

#include "ApiBot.h"

#include <gtk/gtk.h>
#include <string>

class MainWindow
{
public:
    inline MainWindow(std::string path_to_file_config) : api(path_to_file_config) {};
    void init(GtkApplication *app, gpointer user_data);

private:
    ApiBot api;
    
    std::string message_buffer;
    std::string id_buffer;

    GtkApplication *app;
    GtkTextBuffer *buffer_all_send_message;
    GtkEntryBuffer *buffer_entry_id;
    GtkTextBuffer *buffer_send_message_by_id;
    
    static void sendTextMessageToAll_cliked(GtkButton *button, gpointer g_main_window);
    static void sendTextMessageToUserById_cliked(GtkButton *button, gpointer g_main_window);
    static void on_text_change(GtkTextBuffer *buffer, GtkWidget *label); 
    static void cancel(GtkWidget* widget, gpointer ptr);       
    static void send_message_to_all(GtkWidget* widget, gpointer g_main_window);       
    static void send_message_by_id(GtkWidget* widget, gpointer pg_main_windowtr);       
 
    void create_dialog_info(std::string title, std::string message);
    void create_dialog_quest(std::string title, std::string message, 
            void(*ok_void)(GtkWidget* widget, gpointer user_data),
            void(*no_void)(GtkWidget* widget, gpointer user_data),
            gpointer user_data);
};
