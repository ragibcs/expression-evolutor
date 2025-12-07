#include "codegen.h"
#include "error_handler.h"
#include "ui.h"
#include <gtk/gtk.h>
#include <stdio.h>
#include <string.h>

extern int yyparse(void);
extern void *yy_scan_string(const char *str);
extern void yy_delete_buffer(void *buffer);
extern int yylineno;
extern void reset_parser(void);

void compile(GtkWidget *w, gpointer data) {
  char *in = get_input_text();
  if (!in || !strlen(in)) {
    set_output_text("⚠️ No input code!");
    return;
  }

  // Check if input ends with semicolon (basic check)
  char *trimmed = in;
  int len = strlen(in);
  while (len > 0 && (in[len - 1] == ' ' || in[len - 1] == '\n' ||
                     in[len - 1] == '\r' || in[len - 1] == '\t')) {
    len--;
  }

  int missing_semicolon = 0;
  if (len > 0 && in[len - 1] != ';') {
    missing_semicolon = 1;
  }

  init_code();
  init_err();
  reset_parser();
  yylineno = 1;
  void *buf = yy_scan_string(in);
  yyparse();
  yy_delete_buffer(buf);

  char out[30000];
  int pos = 0;
  int valid = get_stmt_count();
  int errs = get_err_count();
  int total = valid + errs;

  // If nothing was parsed and there's missing semicolon
  if (total == 0 && missing_semicolon) {
    pos += sprintf(out + pos, "════════════════════════════════════════\n");
    pos += sprintf(out + pos, "📊 COMPILATION SUMMARY\n");
    pos += sprintf(out + pos, "════════════════════════════════════════\n");
    pos += sprintf(out + pos, "Total Expressions: 0\n");
    pos += sprintf(out + pos, "✅ Valid: 0    ❌ Invalid: 1\n");
    pos += sprintf(out + pos, "════════════════════════════════════════\n\n");
    pos += sprintf(out + pos, "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
    pos += sprintf(out + pos, "❌ Parse Error\n");
    pos +=
        sprintf(out + pos,
                "💡 Suggestion: Missing semicolon (;) at end of statement\n\n");
    set_output_text(out);
    g_free(in);
    return;
  }

  // If nothing was parsed at all
  if (total == 0) {
    pos += sprintf(out + pos, "════════════════════════════════════════\n");
    pos += sprintf(out + pos, "📊 COMPILATION SUMMARY\n");
    pos += sprintf(out + pos, "════════════════════════════════════════\n");
    pos += sprintf(out + pos, "Total Expressions: 0\n");
    pos += sprintf(out + pos, "⚠️ No valid statements found\n");
    pos += sprintf(out + pos, "════════════════════════════════════════\n\n");
    pos +=
        sprintf(out + pos, "💡 Hint: Statements must end with semicolon (;)\n");
    pos += sprintf(out + pos, "   Example: x = 5 + 3;\n");
    set_output_text(out);
    g_free(in);
    return;
  }

  // Show summary header
  pos += sprintf(out + pos, "════════════════════════════════════════\n");
  pos += sprintf(out + pos, "📊 COMPILATION SUMMARY\n");
  pos += sprintf(out + pos, "════════════════════════════════════════\n");
  pos += sprintf(out + pos, "Total Expressions: %d\n", total);
  pos += sprintf(out + pos, "✅ Valid: %d    ❌ Invalid: %d\n", valid, errs);
  pos += sprintf(out + pos, "════════════════════════════════════════\n\n");

  // Show valid expressions with their code
  if (valid > 0) {
    pos += sprintf(out + pos, "%s", get_code());
  }

  // Show errors
  if (errs > 0) {
    pos += sprintf(out + pos, "%s", get_errs());
  }

  set_output_text(out);
  g_free(in);
}

int main(int argc, char **argv) {
  gtk_init(&argc, &argv);
  GtkWidget *win = create_main_window();
  g_signal_connect(get_compile_button(), "clicked", G_CALLBACK(compile), NULL);
  gtk_widget_show_all(win);
  gtk_main();
  return 0;
}
