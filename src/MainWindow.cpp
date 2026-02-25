#include "MainWindow.h"
#include "glib.h"

#include <gtk/gtk.h>
#include <string>


void MainWindow::sendTextMessageToAll_cliked(GtkButton *button, gpointer g_main_window)
{
    MainWindow *main_window = static_cast<MainWindow*>(g_main_window);
                        
    GtkTextIter start;
    GtkTextIter end;
    gtk_text_buffer_get_start_iter(main_window->buffer_all_send_message, &start);
    gtk_text_buffer_get_end_iter(main_window->buffer_all_send_message, &end);

    gchar *buf = gtk_text_buffer_get_text(main_window->buffer_all_send_message, &start, &end, FALSE);
    main_window->message_buffer = buf;
    g_free(buf);

    std::string message = "\tDo you want to send message to all user-> \n" + main_window->message_buffer;
    main_window->create_dialog_quest(
            "send message to all user",
            message,
            MainWindow::send_message_to_all,
            MainWindow::cancel, 
            main_window
    );

}

void MainWindow::sendTextMessageToUserById_cliked(GtkButton *button, gpointer g_main_window)
{
    MainWindow *main_window = static_cast<MainWindow*>(g_main_window);
                        
    GtkTextIter start;
    GtkTextIter end;
    gtk_text_buffer_get_start_iter(main_window->buffer_send_message_by_id, &start);
    gtk_text_buffer_get_end_iter(main_window->buffer_send_message_by_id, &end);

    gchar *buf = gtk_text_buffer_get_text(main_window->buffer_send_message_by_id, &start, &end, FALSE);
    main_window->message_buffer = buf;
    g_free(buf);

    main_window->id_buffer = gtk_entry_buffer_get_text(main_window->buffer_entry_id);

    std::string message =
        "\tDo you want to send message to user by id "
        + main_window->id_buffer
        + " -> \n"
        + main_window->message_buffer;

    main_window->create_dialog_quest(
            "send message to user by id",
            message,
            MainWindow::send_message_by_id,
            MainWindow::cancel,
            main_window
    );

}

void MainWindow::init(GtkApplication *app, gpointer user_data)
{
    this->app = app;
    GtkBuilder *builder = gtk_builder_new();
    gtk_builder_add_from_file(builder, "./ui/main.ui", nullptr);

    GObject *window = gtk_builder_get_object (builder, "mianWindow");
    gtk_window_set_application (GTK_WINDOW (window), app);

    GtkCssProvider *cssProvider = gtk_css_provider_new();
    gtk_css_provider_load_from_file(cssProvider, g_file_new_for_path ("./ui/style.css"));
    gtk_style_context_add_provider_for_display(gdk_display_get_default(), GTK_STYLE_PROVIDER(cssProvider),
                                            GTK_STYLE_PROVIDER_PRIORITY_USER);

    g_object_unref(cssProvider);

    gtk_window_set_default_size(GTK_WINDOW(window), 500, 300);
    gtk_window_set_resizable(GTK_WINDOW(window), FALSE);
    
    // hendler allSend page
    GObject *editTextMessageToAll = gtk_builder_get_object(builder, "editTextMessageToAll");
    GObject *viewTextMessageToAll = gtk_builder_get_object(builder, "viewTextMessageToAll");
    GObject *sendTextMessageToAll = gtk_builder_get_object(builder, "sendTextMessageToAll");

    buffer_all_send_message = gtk_text_view_get_buffer(GTK_TEXT_VIEW(editTextMessageToAll));
    g_signal_connect(buffer_all_send_message, "changed", G_CALLBACK(on_text_change), viewTextMessageToAll);
    g_signal_connect(sendTextMessageToAll, "clicked", G_CALLBACK(sendTextMessageToAll_cliked), this);

    // hendler send user by id
    GObject *editTextMessageToUserById = gtk_builder_get_object(builder, "editTextMessageToUserById");
    GObject *viewTextMessageToUserById = gtk_builder_get_object(builder, "viewTextMessageToUserById");
    GObject *sendTextMessageToUserById = gtk_builder_get_object(builder, "sendTextMessageToUserById");
    GObject *entryId = gtk_builder_get_object(builder, "entryId");

    buffer_send_message_by_id = gtk_text_view_get_buffer(GTK_TEXT_VIEW(editTextMessageToUserById));
    buffer_entry_id = gtk_entry_get_buffer(GTK_ENTRY(entryId));

    g_signal_connect(buffer_send_message_by_id, "changed", G_CALLBACK(on_text_change), viewTextMessageToUserById);
    g_signal_connect(sendTextMessageToUserById, "clicked", G_CALLBACK(sendTextMessageToUserById_cliked), this);
    
    gtk_widget_set_visible(GTK_WIDGET(window), TRUE);

}

void MainWindow::on_text_change(GtkTextBuffer *buffer, GtkWidget *label) 
{
    GtkTextIter start, end;
    gtk_text_buffer_get_start_iter(buffer, &start);
    gtk_text_buffer_get_end_iter(buffer, &end);
    gchar *text = gtk_text_buffer_get_text(buffer, &start, &end, FALSE);

    gtk_label_set_text(GTK_LABEL(label), text);
    g_free(text);
}

void MainWindow::create_dialog_info(std::string title, std::string message)
{
    GtkWidget *dialog = gtk_application_window_new(app);
    gtk_window_set_modal(GTK_WINDOW(dialog), TRUE);
    gtk_window_set_title(GTK_WINDOW(dialog), title.c_str());
    gtk_window_set_resizable(GTK_WINDOW(dialog), FALSE);

    GtkWidget *grid = gtk_grid_new();
    gtk_widget_set_hexpand(grid, TRUE);
    gtk_widget_set_vexpand(grid, TRUE);
    gtk_widget_set_margin_end(grid, 5);
    gtk_widget_set_margin_top(grid, 5);
    gtk_widget_set_margin_start(grid, 5);
    gtk_widget_set_margin_bottom(grid, 5);
    gtk_window_set_child (GTK_WINDOW (dialog), grid);

    GtkWidget *label = gtk_label_new(message.c_str());
    gtk_widget_set_margin_end(label, 5);
    gtk_widget_set_margin_top(label, 5);
    gtk_widget_set_margin_start(label, 5);
    gtk_widget_set_margin_bottom(label, 5); 
    gtk_label_set_xalign(GTK_LABEL(label), 0.5);
    gtk_label_set_yalign(GTK_LABEL(label), 0.5);
    gtk_label_set_wrap(GTK_LABEL(label), TRUE);
    gtk_grid_attach(GTK_GRID(grid), label, 0, 0, 1, 1);

    GtkWidget *button;    
    button = gtk_button_new_with_label ("ok");
    gtk_widget_set_margin_end(button, 5);
    gtk_widget_set_margin_top(button, 5);
    gtk_widget_set_margin_start(button, 5);
    gtk_widget_set_margin_bottom(button, 5);
    gtk_grid_attach (GTK_GRID (grid), button, 0, 1, 1, 1);
    g_signal_connect_swapped (button, "clicked", G_CALLBACK (gtk_window_destroy), dialog);
    
    gtk_window_present (GTK_WINDOW (dialog));
}

void MainWindow::create_dialog_quest(std::string title, std::string message,
        void(*ok_void)(GtkWidget* widget, gpointer user_data),
        void(*no_void)(GtkWidget* widget, gpointer user_data),
        gpointer user_data) 
{
    GtkWidget *dialog = gtk_application_window_new(app);
    gtk_window_set_modal(GTK_WINDOW(dialog), TRUE);
    gtk_window_set_title(GTK_WINDOW(dialog), title.c_str());
    gtk_window_set_default_size(GTK_WINDOW(dialog), 300, -1);
    gtk_window_set_resizable(GTK_WINDOW(dialog), FALSE);


    GtkWidget *grid = gtk_grid_new();
    gtk_widget_set_hexpand(grid, TRUE);
    gtk_widget_set_vexpand(grid, TRUE);
    gtk_widget_set_margin_end(grid, 5);
    gtk_widget_set_margin_top(grid, 5);
    gtk_widget_set_margin_start(grid, 5);
    gtk_widget_set_margin_bottom(grid, 5);
    gtk_window_set_child (GTK_WINDOW (dialog), grid);

    GtkWidget *label = gtk_label_new(message.c_str());
    gtk_label_set_wrap(GTK_LABEL(label), TRUE);
    gtk_grid_attach(GTK_GRID(grid), label, 0, 0, 2, 1);

    GtkWidget *button;    
    button = gtk_button_new_with_label ("yes");
    gtk_widget_set_margin_end(button, 5);
    gtk_widget_set_margin_top(button, 5);
    gtk_widget_set_margin_start(button, 5);
    gtk_widget_set_margin_bottom(button, 5);
    g_signal_connect (button, "clicked", G_CALLBACK (ok_void), user_data);
    gtk_grid_attach (GTK_GRID (grid), button, 0, 1, 1, 1);
    g_signal_connect_swapped (button, "clicked", G_CALLBACK (gtk_window_destroy), dialog);

    button = gtk_button_new_with_label("no");
    gtk_widget_set_margin_end(button, 5);
    gtk_widget_set_margin_top(button, 5);
    gtk_widget_set_margin_start(button, 5);
    gtk_widget_set_margin_bottom(button, 5);
    g_signal_connect (button, "clicked", G_CALLBACK (no_void), user_data);
    gtk_grid_attach(GTK_GRID (grid), button, 1, 1, 1, 1);
    g_signal_connect_swapped (button, "clicked", G_CALLBACK (gtk_window_destroy), dialog);

    gtk_window_present (GTK_WINDOW (dialog));
}

void MainWindow::cancel(GtkWidget* widget, gpointer ptr)
{
    g_print("cancel\n");
}

void MainWindow::send_message_to_all(GtkWidget* widget, gpointer g_main_window)
{
    MainWindow *main_Window = static_cast<MainWindow*>(g_main_window);

    auto res = main_Window->api.send_message_to_all_users(main_Window->message_buffer);
    if (res == 200)
    {
        main_Window->create_dialog_info("message sent info", "Message sent");
    } else 
    {
        main_Window->create_dialog_info("message sent err", "!! message NOT sent !! code error -> " + std::to_string(res));
    }

    main_Window->message_buffer = "";
}

void MainWindow::send_message_by_id(GtkWidget* widget, gpointer g_main_window)
{
    MainWindow *main_Window = static_cast<MainWindow*>(g_main_window);

    auto res = main_Window->api.send_message_to_user_by_id(main_Window->message_buffer, main_Window->id_buffer);
    if (res == 200)
    {
        main_Window->create_dialog_info("message sent info", "Message sented");
    } else 
    {
        main_Window->create_dialog_info("message sent err", "!! message NOT sent !! code error -> " + std::to_string(res));
    }

    main_Window->message_buffer = "";
    main_Window->id_buffer = "";
}
