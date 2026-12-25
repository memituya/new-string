#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct sdshdr {
    size_t len;
    size_t free;
    char s[];
};

typedef char* sds;

char *newstring(const char* t) {
    size_t len = strlen(t);
    size_t head_len = sizeof(struct sdshdr);
    void *buf = malloc(head_len + len + 1);
    if (buf == NULL) {
        perror("Could not alllocate memory for String");
        exit(1);
    }
    struct sdshdr *hdr = buf;
    hdr->len = len;
    hdr->free = 0;
    strcpy(hdr->s, t);

    hdr->s[len] = '\0';
    return hdr->s;
}

struct sdshdr *getheader(sds string) {
    return (struct sdshdr *) (string - sizeof(struct sdshdr));
}

sds stringcat(sds base, const char *t) {
    size_t t_len = strlen(t);

    struct sdshdr *hdr = getheader(base);
    size_t base_len = hdr->len;

    if (hdr->free >= t_len) {
        // okay, there enough free space, just copy the string
        memcpy(hdr->s + base_len, t, t_len + 1);
        hdr->len += t_len;
        hdr->free -= t_len;
        return hdr->s;
    }
    else {
        size_t new_len = base_len + t_len;

        struct sdshdr *newhdr = realloc(hdr, sizeof(struct sdshdr) + new_len + 1);

        if (newhdr == NULL){
            perror("realloc failed");
            exit(1);
        }
        memcpy(newhdr->s + base_len, t, t_len + 1);
        newhdr->len = new_len;
        newhdr->free = 0;
        return newhdr->s;
    }
}

int main() {
    char* s = newstring("I like ");
    printf("%s\n", s);
    
    sds cat = stringcat(s, "Apples");
    printf("%s\n", cat);

    return 0;
}