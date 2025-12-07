#include "ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static GtkTextBuffer *in_buf = NULL, *out_buf = NULL;
static GtkWidget *btn = NULL;

static char *read_file(const char *f) {
  FILE *fp = fopen(f, "r");
  if (!fp)
    return NULL;
  fseek(fp, 0, SEEK_END);
  long len = ftell(fp);
  fseek(fp, 0, SEEK_SET);
  char *c = malloc(len + 1);
  if (c) {
    fread(c, 1, len, fp);
    c[len] = '\0';
  }
  fclose(fp);
  return c;
}

static void open_file(GtkWidget *w, gpointer d) {
  GtkWidget *dlg = gtk_file_chooser_dialog_new(
      "Open File", GTK_WINDOW(d), GTK_FILE_CHOOSER_ACTION_OPEN, "_Cancel",
      GTK_RESPONSE_CANCEL, "_Open", GTK_RESPONSE_ACCEPT, NULL);
  if (gtk_dialog_run(GTK_DIALOG(dlg)) == GTK_RESPONSE_ACCEPT) {
    char *f = gtk_file_chooser_get_filename(GTK_FILE_CHOOSER(dlg));
    char *c = read_file(f);
    if (c) {
      gtk_text_buffer_set_text(in_buf, c, -1);
      free(c);
    } else {
      gtk_text_buffer_set_text(out_buf, "❌ Error: Could not read file!", -1);
    }
    g_free(f);
  }
  gtk_widget_destroy(dlg);
}

static void clear_all(GtkWidget *w, gpointer d) {
  gtk_text_buffer_set_text(in_buf, "", -1);
  gtk_text_buffer_set_text(out_buf, "", -1);
}

GtkWidget *create_main_window(void) {
  GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
  gtk_window_set_title(GTK_WINDOW(win), "Mini Expression Compiler");
  gtk_window_set_default_size(GTK_WINDOW(win), 800, 600);
  gtk_container_set_border_width(GTK_CONTAINER(win), 10);
  g_signal_connect(win, "destroy", G_CALLBACK(gtk_main_quit), NULL);

  GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
  gtk_container_add(GTK_CONTAINER(win), vbox);

  GtkWidget *title = gtk_label_new(NULL);
  gtk_label_set_markup(
      GTK_LABEL(title),
      "<span font='16' weight='bold'>Mini Expression Compiler</span>");
  gtk_box_pack_start(GTK_BOX(vbox), title, FALSE, FALSE, 5);

  GtkWidget *in_lbl = gtk_label_new(NULL);
  gtk_label_set_markup(GTK_LABEL(in_lbl),
                       "<span weight='bold'>Input Code:</span>");
  gtk_widget_set_halign(in_lbl, GTK_ALIGN_START);
  gtk_box_pack_start(GTK_BOX(vbox), in_lbl, FALSE, FALSE, 0);

  GtkWidget *in_scr = gtk_scrolled_window_new(NULL, NULL);
  gtk_widget_set_size_request(in_scr, -1, 200);
  GtkWidget *in_view = gtk_text_view_new();
  in_buf = gtk_text_view_get_buffer(GTK_TEXT_VIEW(in_view));
  gtk_container_add(GTK_CONTAINER(in_scr), in_view);
  gtk_box_pack_start(GTK_BOX(vbox), in_scr, TRUE, TRUE, 0);

  GtkWidget *bbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
  gtk_box_pack_start(GTK_BOX(vbox), bbox, FALSE, FALSE, 5);

  GtkWidget *open_btn = gtk_button_new_with_label("📁 Open File");
  g_signal_connect(open_btn, "clicked", G_CALLBACK(open_file), win);
  gtk_box_pack_start(GTK_BOX(bbox), open_btn, TRUE, TRUE, 0);

  btn = gtk_button_new_with_label("⚙️ Compile");
  gtk_box_pack_start(GTK_BOX(bbox), btn, TRUE, TRUE, 0);

  GtkWidget *clr_btn = gtk_button_new_with_label("🗑️ Clear");
  g_signal_connect(clr_btn, "clicked", G_CALLBACK(clear_all), NULL);
  gtk_box_pack_start(GTK_BOX(bbox), clr_btn, TRUE, TRUE, 0);

  GtkWidget *exit_btn = gtk_button_new_with_label("❌ Exit");
  g_signal_connect(exit_btn, "clicked", G_CALLBACK(gtk_main_quit), NULL);
  gtk_box_pack_start(GTK_BOX(bbox), exit_btn, TRUE, TRUE, 0);

  GtkWidget *out_lbl = gtk_label_new(NULL);
  gtk_label_set_markup(GTK_LABEL(out_lbl),
                       "<span weight='bold'>Output:</span>");
  gtk_widget_set_halign(out_lbl, GTK_ALIGN_START);
  gtk_box_pack_start(GTK_BOX(vbox), out_lbl, FALSE, FALSE, 5);

  GtkWidget *out_scr = gtk_scrolled_window_new(NULL, NULL);
  gtk_widget_set_size_request(out_scr, -1, 200);
  GtkWidget *out_view = gtk_text_view_new();
  gtk_text_view_set_editable(GTK_TEXT_VIEW(out_view), FALSE);
  out_buf = gtk_text_view_get_buffer(GTK_TEXT_VIEW(out_view));
  gtk_container_add(GTK_CONTAINER(out_scr), out_view);
  gtk_box_pack_start(GTK_BOX(vbox), out_scr, TRUE, TRUE, 0);

  return win;
}

GtkTextBuffer *get_input_buffer(void) { return in_buf; }
GtkTextBuffer *get_output_buffer(void) { return out_buf; }
GtkWidget *get_compile_button(void) { return btn; }

void set_output_text(const char *t) {
  if (out_buf)
    gtk_text_buffer_set_text(out_buf, t, -1);
}

char *get_input_text(void) {
  if (!in_buf)
    return NULL;
  GtkTextIter s, e;
  gtk_text_buffer_get_start_iter(in_buf, &s);
  gtk_text_buffer_get_end_iter(in_buf, &e);
  return gtk_text_buffer_get_text(in_buf, &s, &e, FALSE);
}

void clear_all_text(void) {
  if (in_buf)
    gtk_text_buffer_set_text(in_buf, "", -1);
  if (out_buf)
    gtk_text_buffer_set_text(out_buf, "", -1);
}
