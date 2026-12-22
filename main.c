#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    size_t len;
    size_t free;
    char s[];
} shdr;

char *newstring(const char* t) {
    size_t len = sizeof(t);
    size_t head_len = sizeof(t);
    void *buf = malloc(head_len + len + 1);
    if (buf == NULL)
        exit(1);

    strcpy((buf+head_len), t);

    return (char*) (buf + head_len);
}

int main() {
    char* s = newstring("hello string");

    printf("%c", s);
    
    return 0;
}