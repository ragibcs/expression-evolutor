#ifndef UI_H
#define UI_H

#include <gtk/gtk.h>

// Create and initialize the main GTK window
GtkWidget* create_main_window(void);

// Get the input text buffer
GtkTextBuffer* get_input_buffer(void);

// Get the output text buffer
GtkTextBuffer* get_output_buffer(void);

// Get the compile button widget
GtkWidget* get_compile_button(void);

// Set output text
void set_output_text(const char* text);

// Get input text
char* get_input_text(void);

// Clear both input and output
void clear_all_text(void);

#endif // UI_H
