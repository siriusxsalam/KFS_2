#include "kernel.h"

size_t  strlen(const char   *str) {
    size_t l = 0;
    
    while (str[l] != '\0')
        l++;
    
    return l;
}

int     strcmp(const char   *str1, const char   *str2) {
    while (*str1 && (*str1 == *str2))
    {
        str1++;
        str2++;
    }

    return (unsigned char)*str1 - (unsigned char)*str2;
}

void    *memset(void    *ptr, int   value, size_t   num) {
    uint8_t  *byte_ptr = (uint8_t *)ptr;

    for (size_t i = 0; i < num; i++)
        byte_ptr[i] = (uint8_t)value;

    return ptr;
}

void    *memcpy(void    *dest, const void    *src, size_t   num) {
    uint8_t  *dst = (uint8_t *)dest;
    const uint8_t    *source = (const uint8_t *)src;

    for (size_t i = 0; i < num; i++)
        dst[i] = source[i];

    return dest;
}
