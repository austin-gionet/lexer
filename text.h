#ifndef _TEXT_H
#define _TEXT_H

typedef struct {
    const char *data;
    int count;
} String;

#define STRING_LITERAL(literal) (String) {(literal), sizeof(literal) - 1}

static inline int is_whitespace(char c) {
    return c == ' ' || (c >= 0x09 && c <= 0x0D);
}

static inline int is_upper(char c) {
    return c >= 'A' && c <= 'Z';
}

static inline int is_lower(char c) {
    return c >= 'a' && c <= 'z';
}

static inline int is_letter(char c) {
    return is_upper(c) || is_lower(c);
}

static inline int is_digit(char c) {
    return c >= '0' && c <= '9';
}

static inline int is_alphanumeric(char c) {
    return is_letter(c) || is_digit(c);
}

static inline int cstring_count(const char *cstring) {
    int count = 0;
    while (cstring[count] != 0) count++;
    return count;
}

static inline String string_from_cstring(const char *cstring) {
    return (String) {cstring, cstring_count(cstring)};
}

static inline String string_strip_left(String string) {
    while (is_whitespace(*string.data) && string.count > 0) {
        string.data++;
        string.count--;
    }
    return string;
}

static inline String string_strip_right(String string) {
    while (is_whitespace(string.data[string.count - 1]) && string.count > 0) {
        string.count--;
    }
    return string;
}

static inline String string_strip(String string) {
    return string_strip_right(string_strip_left(string));
}

static inline int string_equal(String first, String second) {
    if (first.count != second.count) return 0;
    for (int i = 0; i < first.count; i++) {
        if (first.data[i] != second.data[i])
            return 0;
    }
    return 1;
}

static inline int string_starts_with(String string, String start) {
    if (string.count < start.count) return 0;
    return string_equal((String) {string.data, start.count}, start);
}

static inline int string_ends_with(String string, String end) {
    if (string.count < end.count) return 0;
    return string_equal((String) {string.data + string.count - end.count, end.count}, end);
}

static inline String string_chop_left(String *string, int count) {
    String result;
    if (count > string->count) {
        result = *string;
        string->data += string->count;
        string->count = 0;
    } else {
        result = (String) {string->data, count};
        string->data += count;
        string->count -= count;
    }
    return result;
}

static inline String string_chop_right(String *string, int count) {
    String result;
    if (count > string->count) {
        result = *string;
        string->count = 0;
    } else {
        result = (String) {string->data + string->count - count, count};
        string->count -= count;
    }
    return result;
}

#endif // _TEXT_H
