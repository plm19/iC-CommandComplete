#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>

#define MAX_LINE 1024
#define MAX_MATCHES 256
#define MAX_NAME 256

get_matches(partial, matches)
    char *partial;
    char matches[MAX_MATCHES][MAX_NAME];
{
    DIR *dir;
    struct dirent *entry;
    int count = 0;
    int len;

    dir = opendir(".");
    if (dir == NULL) return 0;

    len = strlen(partial);

    while ((entry = readdir(dir)) != NULL) {
        if (count >= MAX_MATCHES) break;
        if (strncmp(entry->d_name, partial, len) == 0) {
            strcpy(matches[count], entry->d_name);
            count++;
        }
    }

    closedir(dir);
    return count;
}

main()
{
    char line[MAX_LINE];
    char *last_space;
    char *partial;
    char clean_partial[MAX_NAME];
    char matches[MAX_MATCHES][MAX_NAME];
    int n, i;
    char *completion;
    char *p, *end;

    if (fgets(line, MAX_LINE, stdin) == NULL) exit(1);

    last_space = strrchr(line, ' ');
    partial = last_space ? last_space + 1 : line;

    /* trim trailing whitespace from partial */
    strncpy(clean_partial, partial, MAX_NAME - 1);
    clean_partial[MAX_NAME - 1] = '\0';
    end = clean_partial + strlen(clean_partial) - 1;
    while (end >= clean_partial && (*end == ' ' || *end == '\t' || *end == '\n')) {
        *end-- = '\0';
    }

    n = get_matches(clean_partial, matches);

    if (n == 0) {
        /* do nothing */
        exit(0);
    }

    if (n == 1) {
        completion = matches[0] + strlen(clean_partial);
        printf("%s", completion);
        fflush(stdout);
        exit(0);
    }

    /* multiple matches: one per line */
    for (i = 0; i < n; i++) {
        printf("%s\n", matches[i]);
    }
    fflush(stdout);

    exit(0);
}
