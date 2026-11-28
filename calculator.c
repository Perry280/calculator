#include "lexer.h"
#include "parser.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *concat_input_expression(int argc, char *argv[]) {
    const int args = argc - 1;
    char **const strings = argv + 1;
    size_t input_len = 0;

    for (int i = 0; i < args; i++)
        input_len += strlen(strings[i]);

    const size_t spaces = (size_t)(argc - 1);
    bool is_token = true;
    char *const input = calloc(input_len + spaces + 1, sizeof(char));
    for (int i = 0; i < args;) {
        strcat(input, is_token ? strings[i++] : " ");
        is_token = !is_token;
    }

    return input;
}

static void parse(const char *input, const gvec_t *tokens) {
    double expr_res = 0;
    err_msg_t err = {};
    switch (recursive_descent_parser(tokens, &expr_res, &err)) {
        case P_OK:
            print_expr_res(input, expr_res);
            break;
        case P_EINVAL:
            fprintf(stderr, "ERROR: Invalid argument.\n");
            break;
        case P_ENOMEM:
            fprintf(stderr, "ERROR: malloc failed.\n");
            break;
        case P_SYNERR:
            print_err_msg(input, err);
            break;
    }
}

static void evaluate(const char *input) {
    gvec_t *tokens = nullptr;
    err_msg_t err = {};

    switch (tokenize(input, &tokens, &err)) {
        case L_OK:
            parse(input, tokens);
            break;
        case L_EINVAL:
            fprintf(stderr, "ERROR: Empty input.\n");
            break;
        case L_ENOMEM:
            fprintf(stderr, "ERROR: malloc failed.\n");
            break;
        case L_ERROR:
            print_err_msg(input, err);
            break;
    }

    gvec_free(tokens);
}

int main(int argc, char *argv[]) {
    if (argc <= 1) {
        fprintf(stderr, "String to evaluate not found.\n");
        exit(EXIT_FAILURE);
    }

    char *input = argc == 2 ? argv[1] : concat_input_expression(argc, argv);
    // printf("Input: %s\n", input);

    evaluate(input);

    if (argc > 2)
        free(input);

    return 0;
}
