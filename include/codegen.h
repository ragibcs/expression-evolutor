#ifndef CODEGEN_H
#define CODEGEN_H

void init_code();
char *get_code();
int get_stmt_count();
void clear_code();
char *mktmp();
void add(const char *d, const char *s1, const char *s2);
void sub(const char *d, const char *s1, const char *s2);
void mul(const char *d, const char *s1, const char *s2);
void divi(const char *d, const char *s1, const char *s2);
void assign(const char *v, const char *val);
void reset_tmp();
void emit_block_sep();
void set_curr_stmt(const char *stmt);
void set_stmt_num(int n);

#endif
