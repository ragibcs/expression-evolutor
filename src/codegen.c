#include "codegen.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char output[20000]; // Combined output buffer
static int out_pos = 0;
static int tc = 0;
static int stmt_count = 0;
static int curr_stmt_num = 0;
static char curr_stmt[256]; // Current statement text

// Temp buffers for current statement
static char tac_buf[1000];
static char asm_buf[1000];
static int tac_pos = 0, asm_pos = 0;

void init_code() {
  output[0] = 0;
  out_pos = 0;
  tc = 0;
  stmt_count = 0;
  curr_stmt_num = 0;
  curr_stmt[0] = 0;
  tac_buf[0] = 0;
  asm_buf[0] = 0;
  tac_pos = 0;
  asm_pos = 0;
}

char *get_code() { return output; }
int get_stmt_count() { return stmt_count; }

void clear_code() {
  output[0] = 0;
  out_pos = 0;
  tc = 0;
  stmt_count = 0;
}

void set_curr_stmt(const char *stmt) {
  strncpy(curr_stmt, stmt, 255);
  curr_stmt[255] = 0;
}

void set_stmt_num(int n) { curr_stmt_num = n; }

char *mktmp() {
  char *t = malloc(16);
  sprintf(t, "T%d", tc++);
  return t;
}

void reset_tmp() {
  tc = 0;
  tac_buf[0] = 0;
  asm_buf[0] = 0;
  tac_pos = 0;
  asm_pos = 0;
}

void emit_block_sep() {
  stmt_count++;
  // Output for this valid statement
  out_pos += sprintf(output + out_pos, "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
  out_pos += sprintf(output + out_pos, "📌 Expression %d: %s\n", curr_stmt_num,
                     curr_stmt);
  out_pos += sprintf(output + out_pos, "✅ Valid\n\n");
  out_pos += sprintf(output + out_pos, "📝 Three-Address Code:\n%s\n", tac_buf);
  out_pos += sprintf(output + out_pos, "💻 Assembly Code:\n%s\n", asm_buf);
}

void add(const char *d, const char *s1, const char *s2) {
  tac_pos += sprintf(tac_buf + tac_pos, "%s = %s + %s\n", d, s1, s2);
  asm_pos += sprintf(asm_buf + asm_pos, "ADD %s, %s, %s\n", d, s1, s2);
}

void sub(const char *d, const char *s1, const char *s2) {
  tac_pos += sprintf(tac_buf + tac_pos, "%s = %s - %s\n", d, s1, s2);
  asm_pos += sprintf(asm_buf + asm_pos, "SUB %s, %s, %s\n", d, s1, s2);
}

void mul(const char *d, const char *s1, const char *s2) {
  tac_pos += sprintf(tac_buf + tac_pos, "%s = %s * %s\n", d, s1, s2);
  asm_pos += sprintf(asm_buf + asm_pos, "MUL %s, %s, %s\n", d, s1, s2);
}

void divi(const char *d, const char *s1, const char *s2) {
  tac_pos += sprintf(tac_buf + tac_pos, "%s = %s / %s\n", d, s1, s2);
  asm_pos += sprintf(asm_buf + asm_pos, "DIV %s, %s, %s\n", d, s1, s2);
}

void assign(const char *v, const char *val) {
  tac_pos += sprintf(tac_buf + tac_pos, "%s = %s\n", v, val);
  asm_pos += sprintf(asm_buf + asm_pos, "MOV %s, %s\n", v, val);
}
