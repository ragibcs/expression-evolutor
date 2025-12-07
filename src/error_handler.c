#include "error_handler.h"
#include <stdio.h>
#include <string.h>

static char errs[10000];
static int pos = 0, cnt = 0;
static int err_num = 0;

void init_err() {
  errs[0] = 0;
  pos = 0;
  cnt = 0;
  err_num = 0;
}

char *get_errs() { return errs; }

void clear_errs() {
  errs[0] = 0;
  pos = 0;
  cnt = 0;
  err_num = 0;
}

int has_err() { return cnt > 0; }
int get_err_count() { return cnt; }

void set_err_num(int n) { err_num = n; }

void err(const char *msg, int line) {
  cnt++;
  pos += sprintf(errs + pos, "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
  pos += sprintf(errs + pos, "📌 Expression %d (line %d)\n", err_num, line);
  pos += sprintf(errs + pos, "❌ %s\n\n", msg);
}

void err2(const char *msg, const char *sug, int line) {
  cnt++;
  pos += sprintf(errs + pos, "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
  pos += sprintf(errs + pos, "📌 Expression %d (line %d)\n", err_num, line);
  pos += sprintf(errs + pos, "❌ %s\n", msg);
  pos += sprintf(errs + pos, "💡 Suggestion: %s\n\n", sug);
}
