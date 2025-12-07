#ifndef ERROR_HANDLER_H
#define ERROR_HANDLER_H

void init_err();
char *get_errs();
void clear_errs();
int has_err();
int get_err_count();
void set_err_num(int n);
void err(const char *msg, int line);
void err2(const char *msg, const char *sug, int line);

#endif
