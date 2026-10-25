#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern void * open_character_stream(char fname[]);
extern char get_char(void *fp);
extern char unget_char(char ch, void *fp);
extern void * open_token_stream(char fname[]);
extern char * get_token(void *tp);
extern int is_token_end(int str_com_id, char ch);
extern int token_type(char tok[]);
extern void print_token(char tok[]);
extern int is_eof_token(char tok[]);
extern int is_comment(char ident[]);
extern int is_keyword(char str[]);
extern int is_char_constant(char str[]);
extern int is_num_constant(char str[]);
extern int is_str_constant(char str[]);
extern int is_identifier(char str[]);
extern int unget_error(void *fp);
extern void print_spec_symbol(char str[]);
extern int is_spec_symbol(char str[]);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "open_character_stream") == 0) {
        const char *fname_path = scenario_temp_file(scenario_find_arg(argc, names, values, "fname"));
        void * result = open_character_stream((char *)fname_path);
        if (result != NULL) {
            scenario_handle_put(scenario_find_arg(argc, names, values, "__bind"), result);
            snprintf(ret, ret_sz, "%s", scenario_find_arg(argc, names, values, "__bind"));
        } else {
            snprintf(ret, ret_sz, "null");
        }
        return 0;
    }
    if (strcmp(call, "get_char") == 0) {
        void * fp_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "fp"));
        if (fp_ptr == NULL) return 1;
        char result = get_char(fp_ptr);
        if (result >= 32 && result < 127)
            snprintf(ret, ret_sz, "%c", result);
        else
            snprintf(ret, ret_sz, "%d", (int)(unsigned char)result);
        return 0;
    }
    if (strcmp(call, "unget_char") == 0) {
        const char *ch_raw = scenario_find_arg(argc, names, values, "ch");
        char ch_val = (ch_raw[0] >= '0' && ch_raw[0] <= '9')
            || ch_raw[0] == '-' ? (char)atoi(ch_raw) : ch_raw[0];
        void * fp_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "fp"));
        if (fp_ptr == NULL) return 1;
        char result = unget_char(ch_val, fp_ptr);
        if (result >= 32 && result < 127)
            snprintf(ret, ret_sz, "%c", result);
        else
            snprintf(ret, ret_sz, "%d", (int)(unsigned char)result);
        return 0;
    }
    if (strcmp(call, "open_token_stream") == 0) {
        const char *fname_path = scenario_temp_file(scenario_find_arg(argc, names, values, "fname"));
        void * result = open_token_stream((char *)fname_path);
        if (result != NULL) {
            scenario_handle_put(scenario_find_arg(argc, names, values, "__bind"), result);
            snprintf(ret, ret_sz, "%s", scenario_find_arg(argc, names, values, "__bind"));
        } else {
            snprintf(ret, ret_sz, "null");
        }
        return 0;
    }
    if (strcmp(call, "get_token") == 0) {
        void * tp_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "tp"));
        if (tp_ptr == NULL) return 1;
        char * result = get_token(tp_ptr);
        snprintf(ret, ret_sz, "%s", result != NULL ? result : "");
        return 0;
    }
    if (strcmp(call, "is_token_end") == 0) {
        int str_com_id_val = atoi(scenario_find_arg(argc, names, values, "str_com_id"));
        const char *ch_raw = scenario_find_arg(argc, names, values, "ch");
        char ch_val = (ch_raw[0] >= '0' && ch_raw[0] <= '9')
            || ch_raw[0] == '-' ? (char)atoi(ch_raw) : ch_raw[0];
        int result = is_token_end(str_com_id_val, ch_val);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "token_type") == 0) {
        char tok_buf[8192];
        snprintf(tok_buf, sizeof tok_buf, "%s", scenario_find_arg(argc, names, values, "tok"));
        int result = token_type(tok_buf);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "print_token") == 0) {
        char tok_buf[8192];
        snprintf(tok_buf, sizeof tok_buf, "%s", scenario_find_arg(argc, names, values, "tok"));
        print_token(tok_buf);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "is_eof_token") == 0) {
        char tok_buf[8192];
        snprintf(tok_buf, sizeof tok_buf, "%s", scenario_find_arg(argc, names, values, "tok"));
        int result = is_eof_token(tok_buf);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "is_comment") == 0) {
        char ident_buf[8192];
        snprintf(ident_buf, sizeof ident_buf, "%s", scenario_find_arg(argc, names, values, "ident"));
        int result = is_comment(ident_buf);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "is_keyword") == 0) {
        char str_buf[8192];
        snprintf(str_buf, sizeof str_buf, "%s", scenario_find_arg(argc, names, values, "str"));
        int result = is_keyword(str_buf);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "is_char_constant") == 0) {
        char str_buf[8192];
        snprintf(str_buf, sizeof str_buf, "%s", scenario_find_arg(argc, names, values, "str"));
        int result = is_char_constant(str_buf);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "is_num_constant") == 0) {
        char str_buf[8192];
        snprintf(str_buf, sizeof str_buf, "%s", scenario_find_arg(argc, names, values, "str"));
        int result = is_num_constant(str_buf);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "is_str_constant") == 0) {
        char str_buf[8192];
        snprintf(str_buf, sizeof str_buf, "%s", scenario_find_arg(argc, names, values, "str"));
        int result = is_str_constant(str_buf);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "is_identifier") == 0) {
        char str_buf[8192];
        snprintf(str_buf, sizeof str_buf, "%s", scenario_find_arg(argc, names, values, "str"));
        int result = is_identifier(str_buf);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "unget_error") == 0) {
        void * fp_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "fp"));
        if (fp_ptr == NULL) return 1;
        int result = unget_error(fp_ptr);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "print_spec_symbol") == 0) {
        char str_buf[8192];
        snprintf(str_buf, sizeof str_buf, "%s", scenario_find_arg(argc, names, values, "str"));
        print_spec_symbol(str_buf);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "is_spec_symbol") == 0) {
        char str_buf[8192];
        snprintf(str_buf, sizeof str_buf, "%s", scenario_find_arg(argc, names, values, "str"));
        int result = is_spec_symbol(str_buf);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    (void)argc;
    (void)names;
    (void)values;
    (void)ret;
    (void)ret_sz;
    return 1;
}
