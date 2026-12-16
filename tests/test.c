#define STRINGS_H_IMPLEMENTATION
#include "../src/strings.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    string s = cstr_to_string("Hello, World!");
    assert(s.data != NULL);
    printf("Original string:" SV_FMT "\n", SV_ARG(s));
    string_chop_right(&s);
    assert(s.length == 12 && strcmp(s.data, "Hello, World") == 0);
    printf("After chopping right: " SV_FMT "\n", SV_ARG(s));
    string_chop_left(&s);
    assert(s.length == 11 && strcmp(s.data, "ello, World") == 0);
    printf("After chopping left: " SV_FMT "\n", SV_ARG(s));
    string_free(&s);

    char input[] = "x";
    s = cstr_to_string(input);
    assert(s.data != NULL);
    string_chop_left(&s);
    string_chop_right(&s);
    assert(s.length == 0 && strcmp(s.data, "") == 0);
    assert(strcmp(input, "x") == 0);
    string_free(&s);

    s = cstr_to_string("");
    assert(s.data != NULL);
    string_chop_right(&s);
    string_chop_left(&s);
    assert(s.length == 0 && strcmp(s.data, "") == 0);
    string_free(&s);

    s = cstr_to_string("Hello");
    assert(string_starts_with(&s, 'H'));
    printf("After checking starts with: " SV_FMT "\n", SV_ARG(s));
    bool endswitho = string_ends_with(&s, 'o');
    printf("After checking ends with: " SV_FMT " (endswitho: %d)\n", SV_ARG(s), endswitho);
    bool containse = string_contains(&s, 'e');
    printf("After checking contains: " SV_FMT " (containse: %d)\n", SV_ARG(s), containse);
    printf("After checking equals cstr: " SV_FMT " (equals: %d)\n", SV_ARG(s), string_equals_cstr(&s, "Hello"));
    assert(string_equals_cstr(&s, "Hello"));
    printf("After checking equals cstr: " SV_FMT "\n", SV_ARG(s));
    string_free(&s);
    return 0;
}