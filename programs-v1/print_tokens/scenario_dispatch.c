#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern void * open_character_stream(char FILENAME[]);
extern char get_char(void *stream_ptr);
extern int is_end_of_character_stream(void *stream_ptr);
extern int unget_char(char ch, void *stream_ptr);
extern void * open_token_stream(char FILENAME[]);
extern void * get_token(void *tstream_ptr);
extern void * numeric_case(void *tstream_ptr, void *token_ptr, char ch, char token_str[], int token_ind);
extern void * error_or_eof_case(void *tstream_ptr, void *token_ptr, int cu_state, char token_str[], int token_ind, char ch);
extern int check_delimiter(char ch);
extern int keyword(int state);
extern int special(int state);
extern int skip(void *stream_ptr);
extern int constant(int state, char token_str[], int token_ind);
extern int next_state(int state, char ch);
extern int is_eof_token(void *t);
extern int print_token(void *token_ptr);
extern int get_actual_token(char token_str[], int token_ind);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "open_character_stream") == 0) {
        const char *FILENAME_path = scenario_temp_file(scenario_find_arg(argc, names, values, "FILENAME"));
        void * result = open_character_stream((char *)FILENAME_path);
        if (result != NULL) {
            scenario_handle_put(scenario_find_arg(argc, names, values, "__bind"), result);
            snprintf(ret, ret_sz, "%s", scenario_find_arg(argc, names, values, "__bind"));
        } else {
            snprintf(ret, ret_sz, "null");
        }
        return 0;
    }
    if (strcmp(call, "get_char") == 0) {
        void * stream_ptr_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "stream_ptr"));
        if (stream_ptr_ptr == NULL) return 1;
        char result = get_char(stream_ptr_ptr);
        if (result >= 32 && result < 127)
            snprintf(ret, ret_sz, "%c", result);
        else
            snprintf(ret, ret_sz, "%d", (int)(unsigned char)result);
        return 0;
    }
    if (strcmp(call, "is_end_of_character_stream") == 0) {
        void * stream_ptr_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "stream_ptr"));
        if (stream_ptr_ptr == NULL) return 1;
        int result = is_end_of_character_stream(stream_ptr_ptr);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "unget_char") == 0) {
        const char *ch_raw = scenario_find_arg(argc, names, values, "ch");
        char ch_val = (ch_raw[0] >= '0' && ch_raw[0] <= '9')
            || ch_raw[0] == '-' ? (char)atoi(ch_raw) : ch_raw[0];
        void * stream_ptr_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "stream_ptr"));
        if (stream_ptr_ptr == NULL) return 1;
        int result = unget_char(ch_val, stream_ptr_ptr);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "open_token_stream") == 0) {
        const char *FILENAME_path = scenario_temp_file(scenario_find_arg(argc, names, values, "FILENAME"));
        void * result = open_token_stream((char *)FILENAME_path);
        if (result != NULL) {
            scenario_handle_put(scenario_find_arg(argc, names, values, "__bind"), result);
            snprintf(ret, ret_sz, "%s", scenario_find_arg(argc, names, values, "__bind"));
        } else {
            snprintf(ret, ret_sz, "null");
        }
        return 0;
    }
    if (strcmp(call, "get_token") == 0) {
        void * tstream_ptr_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "tstream_ptr"));
        if (tstream_ptr_ptr == NULL) return 1;
        void * result = get_token(tstream_ptr_ptr);
        if (result != NULL) {
            scenario_handle_put(scenario_find_arg(argc, names, values, "__bind"), result);
            snprintf(ret, ret_sz, "%s", scenario_find_arg(argc, names, values, "__bind"));
        } else {
            snprintf(ret, ret_sz, "null");
        }
        return 0;
    }
    if (strcmp(call, "numeric_case") == 0) {
        void * tstream_ptr_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "tstream_ptr"));
        if (tstream_ptr_ptr == NULL) return 1;
        void * token_ptr_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "token_ptr"));
        if (token_ptr_ptr == NULL) return 1;
        const char *ch_raw = scenario_find_arg(argc, names, values, "ch");
        char ch_val = (ch_raw[0] >= '0' && ch_raw[0] <= '9')
            || ch_raw[0] == '-' ? (char)atoi(ch_raw) : ch_raw[0];
        char token_str_buf[8192];
        snprintf(token_str_buf, sizeof token_str_buf, "%s", scenario_find_arg(argc, names, values, "token_str"));
        int token_ind_val = atoi(scenario_find_arg(argc, names, values, "token_ind"));
        void * result = numeric_case(tstream_ptr_ptr, token_ptr_ptr, ch_val, token_str_buf, token_ind_val);
        if (result != NULL) {
            scenario_handle_put(scenario_find_arg(argc, names, values, "__bind"), result);
            snprintf(ret, ret_sz, "%s", scenario_find_arg(argc, names, values, "__bind"));
        } else {
            snprintf(ret, ret_sz, "null");
        }
        return 0;
    }
    if (strcmp(call, "error_or_eof_case") == 0) {
        void * tstream_ptr_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "tstream_ptr"));
        if (tstream_ptr_ptr == NULL) return 1;
        void * token_ptr_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "token_ptr"));
        if (token_ptr_ptr == NULL) return 1;
        int cu_state_val = atoi(scenario_find_arg(argc, names, values, "cu_state"));
        char token_str_buf[8192];
        snprintf(token_str_buf, sizeof token_str_buf, "%s", scenario_find_arg(argc, names, values, "token_str"));
        int token_ind_val = atoi(scenario_find_arg(argc, names, values, "token_ind"));
        const char *ch_raw = scenario_find_arg(argc, names, values, "ch");
        char ch_val = (ch_raw[0] >= '0' && ch_raw[0] <= '9')
            || ch_raw[0] == '-' ? (char)atoi(ch_raw) : ch_raw[0];
        void * result = error_or_eof_case(tstream_ptr_ptr, token_ptr_ptr, cu_state_val, token_str_buf, token_ind_val, ch_val);
        if (result != NULL) {
            scenario_handle_put(scenario_find_arg(argc, names, values, "__bind"), result);
            snprintf(ret, ret_sz, "%s", scenario_find_arg(argc, names, values, "__bind"));
        } else {
            snprintf(ret, ret_sz, "null");
        }
        return 0;
    }
    if (strcmp(call, "check_delimiter") == 0) {
        const char *ch_raw = scenario_find_arg(argc, names, values, "ch");
        char ch_val = (ch_raw[0] >= '0' && ch_raw[0] <= '9')
            || ch_raw[0] == '-' ? (char)atoi(ch_raw) : ch_raw[0];
        int result = check_delimiter(ch_val);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "keyword") == 0) {
        int state_val = atoi(scenario_find_arg(argc, names, values, "state"));
        int result = keyword(state_val);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "special") == 0) {
        int state_val = atoi(scenario_find_arg(argc, names, values, "state"));
        int result = special(state_val);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "skip") == 0) {
        void * stream_ptr_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "stream_ptr"));
        if (stream_ptr_ptr == NULL) return 1;
        int result = skip(stream_ptr_ptr);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "constant") == 0) {
        int state_val = atoi(scenario_find_arg(argc, names, values, "state"));
        char token_str_buf[8192];
        snprintf(token_str_buf, sizeof token_str_buf, "%s", scenario_find_arg(argc, names, values, "token_str"));
        int token_ind_val = atoi(scenario_find_arg(argc, names, values, "token_ind"));
        int result = constant(state_val, token_str_buf, token_ind_val);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "next_state") == 0) {
        int state_val = atoi(scenario_find_arg(argc, names, values, "state"));
        const char *ch_raw = scenario_find_arg(argc, names, values, "ch");
        char ch_val = (ch_raw[0] >= '0' && ch_raw[0] <= '9')
            || ch_raw[0] == '-' ? (char)atoi(ch_raw) : ch_raw[0];
        int result = next_state(state_val, ch_val);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "is_eof_token") == 0) {
        void * t_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "t"));
        if (t_ptr == NULL) return 1;
        int result = is_eof_token(t_ptr);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "print_token") == 0) {
        void * token_ptr_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "token_ptr"));
        if (token_ptr_ptr == NULL) return 1;
        int result = print_token(token_ptr_ptr);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "get_actual_token") == 0) {
        char token_str_buf[8192];
        snprintf(token_str_buf, sizeof token_str_buf, "%s", scenario_find_arg(argc, names, values, "token_str"));
        int token_ind_val = atoi(scenario_find_arg(argc, names, values, "token_ind"));
        int result = get_actual_token(token_str_buf, token_ind_val);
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
