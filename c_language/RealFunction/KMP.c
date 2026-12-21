#include <string.h>

void buildNext(const char *pattern, int next[]) {
    int i, j;
    int m = strlen(pattern);

    next[0] = 0;

    for (i = 1, j = 0; i < m; i++) {
        while (j != 0 && pattern[i] != pattern[j]) {
            j = next[j - 1];
        }
        if (pattern[i] == pattern[j]) {
            j++;
        }
        next[i] = j;
    }
}

int KMP(const char *text, const char *pattern) {
    int next[100005];
    int i, j;
    int n = strlen(text);
    int m = strlen(pattern);

    if (m == 0) {
        return 0;
    }

    buildNext(pattern, next);

    for (i = 0, j = 0; i < n; i++) {
        while (j != 0 && text[i] != pattern[j]) {
            j = next[j - 1];
        }
        if (text[i] == pattern[j]) {
            j++;
        }
        if (j == m) {
            return i - m + 1;
        }
    }

    return -1;
}