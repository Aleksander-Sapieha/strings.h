#ifndef STRINGS_H
#define STRINGS_H

#define __STRINGS_H_VERSION__ 2
#define SV_FMT "%.*s"
#define SV_ARG(s) (s).length, (s).data

#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
    size_t length;
} string;

void string_chop_right(string *s);
void string_chop_left(string *s);
void string_chop_until(string *s, char c);
void string_chop_until_reverse(string *s, char c); 

void string_trim_left(string *s);
void string_trim_right(string *s);

void string_shrink_to_fit(string *s);

void string_free(string *s); 

/* Copies cstr into owned storage. Free data when done; NULL indicates allocation failure. */
string cstr_to_string(const char *cstr);

char *string_to_cstr(string *s);
void string_clear(string *s);
bool string_is_empty(string *s);
bool string_is_not_empty(string *s);
bool string_starts_with(string *s, char c);
bool string_ends_with(string *s, char c);

bool string_contains(string *s, char c);
bool string_equals(string *s, string *other);
bool string_equals_cstr(string *s, const char *cstr);

#ifdef STRINGS_H_IMPLEMENTATION

string cstr_to_string(const char *cstr) {
    size_t length = strlen(cstr);
    char *data = malloc(length + 1);
    if (data == NULL) {
        return (string){.data = NULL, .length = 0};
    }
    memcpy(data, cstr, length + 1);
    return (string){
        .data = data,
        .length = length
    };
}

char *string_to_cstr(string *s) {
    return s->data;
}

void string_chop_right(string *s) {
    if (s->length > 0) {
        s->length--;
        s->data[s->length] = '\0';
    }
}

void string_chop_left(string *s) {
    if (s->length > 0) {
        memmove(s->data, s->data + 1, s->length - 1);
        s->length--;
        s->data[s->length] = '\0';
    }
}

void string_trim_left(string *s) {
    while (s->length > 0 && s->data[0] == ' ') {
        string_chop_left(s);
    }
}

void string_trim_right(string *s) {
    while (s->length > 0 && s->data[s->length - 1] == ' ') {
        string_chop_right(s);
    }
}

void string_shrink_to_fit(string *s) {
    if (s->length == 0) {
        free(s->data);
        s->data = NULL;
    } else {
        char *new_data = realloc(s->data, s->length + 1);
        if (new_data) {
            s->data = new_data;
        }
    }
}

void string_chop_until(string *s, char c) {
    while (s->length > 0 && s->data[0] != c) {
        string_chop_left(s);
    }
}

void string_chop_until_reverse(string *s, char c) {
    while (s->length > 0 && s->data[s->length - 1] != c) {
        string_chop_right(s);
    }
}

void string_free(string *s) {
    free(s->data);
    s->data = NULL;
    s->length = 0;
}

void string_clear(string *s) {
    s->length = 0;
    if (s->data) {
        s->data[0] = '\0';
    }
}

bool string_is_empty(string *s) {
    return s->length == 0;
}

bool string_is_not_empty(string *s) {
    return s->length != 0;
}

bool string_contains(string *s, char c) {
    for (size_t i = 0; i < s->length; i++) {
        if (s->data[i] == c) {
            return true;
        }
    }
    return false;
}

bool string_starts_with(string *s, char c) {
    return s->length > 0 && s->data[0] == c;
}

bool string_ends_with(string *s, char c) {
    return s->length > 0 && s->data[s->length - 1] == c;
}

bool string_equals(string *s, string *other) {
    if (s->length != other->length) {
        return false;
    }
    return memcmp(s->data, other->data, s->length) == 0;
}

bool string_equals_cstr(string *s, const char *cstr) {
    size_t cstr_length = strlen(cstr);
    if (s->length != cstr_length) {
        return false;
    }
    return memcmp(s->data, cstr, s->length) == 0;
}

#endif // STRINGS_H_IMPLEMENTATION

#endif // STRINGS_H