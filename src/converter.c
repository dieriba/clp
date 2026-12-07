#include "converter.h"

#include "d_general_lib.h"

#include <ctype.h>
#include <errno.h>
#include <stddef.h>
#define TRUE_STR "true"
#define FALSE_STR "false"

#include <limits.h>

static char *parse_signed(const char *s, long long min, long long max, long long *out)
{
    char *endptr;
    errno = 0;
    *out  = strtoll(s, &endptr, 10);

    if (endptr == s || *endptr != 0)
        return "unexpected digit";
    if (errno == ERANGE || *out < min || *out > max)
        return "value too high/low";
    return NULL;
}

static char *parse_unsigned(const char *s, unsigned long long max, unsigned long long *out)
{
    char *endptr;

    errno    = 0;
    size_t i = 0;
    while (isspace((unsigned char) s[i]))
        i++;
    if (s[i] == '-')
        return "unexpected '-'";
    *out = strtoull(s + i, &endptr, 10);
    if (endptr == s + i || *endptr != 0)
        return "unexpected digit";
    if (errno == ERANGE || *out > max)
        return "value too high";
    return NULL;
}

#define DEFINE_SIGNED_CONVERTER(name, T, member, min, max)                                                                                                                                             \
    char *name(const char *s, clp_value_t *value)                                                                                                                                                      \
    {                                                                                                                                                                                                  \
        long long tmp;                                                                                                                                                                                 \
        char     *err_msg = parse_signed(s, min, max, &tmp);                                                                                                                                           \
        if (err_msg == NULL)                                                                                                                                                                           \
            value->member = (T) tmp;                                                                                                                                                                   \
        return err_msg;                                                                                                                                                                                \
    }

#define DEFINE_UNSIGNED_CONVERTER(name, T, member, max)                                                                                                                                                \
    char *name(const char *s, clp_value_t *value)                                                                                                                                                      \
    {                                                                                                                                                                                                  \
        unsigned long long tmp;                                                                                                                                                                        \
        char              *err_msg = parse_unsigned(s, max, &tmp);                                                                                                                                     \
        if (err_msg == NULL)                                                                                                                                                                           \
            value->member = (T) tmp;                                                                                                                                                                   \
        return err_msg;                                                                                                                                                                                \
    }

DEFINE_SIGNED_CONVERTER(s_to_short, short, value_short, SHRT_MIN, SHRT_MAX)
DEFINE_SIGNED_CONVERTER(s_to_int, int, value_int, INT_MIN, INT_MAX)
DEFINE_SIGNED_CONVERTER(s_to_long, long, value_long, LONG_MIN, LONG_MAX)
DEFINE_SIGNED_CONVERTER(s_to_llong, long long, value_llong, LLONG_MIN, LLONG_MAX)
DEFINE_UNSIGNED_CONVERTER(s_to_ushort, unsigned short, value_ushort, USHRT_MAX)
DEFINE_UNSIGNED_CONVERTER(s_to_uint, unsigned int, value_uint, UINT_MAX)
DEFINE_UNSIGNED_CONVERTER(s_to_ulong, unsigned long, value_ulong, ULONG_MAX)
DEFINE_UNSIGNED_CONVERTER(s_to_ullong, unsigned long long, value_ullong, ULLONG_MAX)
DEFINE_UNSIGNED_CONVERTER(s_to_usize, usize, value_usize, SIZE_MAX)

char *s_to_double(const char *s, clp_value_t *value)
{
    char *endptr;
    errno               = 0;
    value->value_double = strtod(s, &endptr);

    if (errno == ERANGE)
        return "value too high/low ";
    else if (endptr == s || *endptr != 0)
        return "unexpected digit";
    return NULL;
}

char *s_to_char(const char *s, clp_value_t *value)
{
    char c = s[0];
    if (c == 0)
        return "cannot parse char from empty string";
    if (s[1] != 0)
        return "too many characters in string";
    value->value_char = c;
    return NULL;
}

char *s_to_string(const char *s, clp_value_t *value)
{
    value->value_d_string_view = d_string_view_from_c_string(s);
    return NULL;
}

char *s_to_bool(const char *s, clp_value_t *value)
{
    if (PSEUDO_FAST_STRCMP(s, TRUE_STR))
        value->value_bool = true;
    else if (PSEUDO_FAST_STRCMP(s, FALSE_STR))
        value->value_bool = false;
    else
        return "expected string to be \"true\" or \"false\"";
    return NULL;
}

const char *type_to_str(clp_type_t type)
{
    switch (type)
    {
    case CLP_TYPE_SHORT:
        return "short";
    case CLP_TYPE_USHORT:
        return "ushort";
    case CLP_TYPE_INT:
        return "int";
    case CLP_TYPE_UINT:
        return "uint";
    case CLP_TYPE_LONG:
        return "long";
    case CLP_TYPE_ULONG:
        return "ulong";
    case CLP_TYPE_LLONG:
        return "llong";
    case CLP_TYPE_ULLONG:
        return "ullong";
    case CLP_TYPE_BOOL:
        return "bool";
    case CLP_TYPE_USIZE:
        return "usize";
    case CLP_TYPE_STR:
        return "str";
    case CLP_TYPE_CHAR:
        return "char";
    case CLP_TYPE_DOUBLE:
        return "double";
    case CLP_TYPE_CUSTOM:
        return "value";
    default:
        break;
    }
    return "UNKNOWN TYPE";
}

conversion_fn_t type_to_conversion_fn(clp_type_t type)
{
    switch (type)
    {
    case CLP_TYPE_USIZE:
        return s_to_usize;
    case CLP_TYPE_SHORT:
        return s_to_short;
    case CLP_TYPE_USHORT:
        return s_to_ushort;
    case CLP_TYPE_INT:
        return s_to_int;
    case CLP_TYPE_UINT:
        return s_to_uint;
    case CLP_TYPE_LONG:
        return s_to_long;
    case CLP_TYPE_ULONG:
        return s_to_ulong;
    case CLP_TYPE_LLONG:
        return s_to_llong;
    case CLP_TYPE_ULLONG:
        return s_to_ullong;
    case CLP_TYPE_STR:
        return s_to_string;
    case CLP_TYPE_CHAR:
        return s_to_char;
    case CLP_TYPE_DOUBLE:
        return s_to_double;
    case CLP_TYPE_BOOL:
        return s_to_bool;
    default:
        break;
    }
    return NULL;
}