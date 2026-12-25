#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    size_t len;
    size_t free;
    char s[];
} shdr;

char *newstring(const char* t) {
    size_t len = strlen(t);
    size_t head_len = sizeof(shdr);
    void *buf = malloc(head_len + len + 1);
    if (buf == NULL) {
        perror("Could not alllocate memory for String");
        exit(1);
    }
    shdr *hdr = buf;
    hdr->len = len;
    hdr->free = 0;
    strcpy(hdr->s, t);

    hdr->s[len] = '\0';
    return hdr->s;
}

int main() {
    char* s = newstring("This is a string created with the newstring method and it works.");

    printf("%s\n", s);
    
    return 0;
}