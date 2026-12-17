#include <stdio.h>
#include <string.h>

#define MAX 100005

char text[MAX], pattern[MAX];
int lps[MAX];
int result[MAX];


void trim(char *s) {
    int len = (int)strlen(s);
    while (len > 0 && (s[len - 1] == '\n' ||
                       s[len - 1] == '\r' ||
                       s[len - 1] == ' '))
        s[--len] = '\0';
}


void computeLPS(const char *pat, int m) {
    int len = 0, i = 1;
    lps[0] = 0;
    while (i < m) {
        if (pat[i] == pat[len]) {
            len++;
            lps[i] = len;
            i++;
        } else if (len != 0) {
            len = lps[len - 1];       
        } else {
            lps[i] = 0;
            i++;
        }
    }
}


int kmpSearch(const char *txt, int n, const char *pat, int m, int circular) {
    int count = 0, j = 0;
    int limit = circular ? n + m - 1 : n;

    for (int i = 0; i < limit; i++) {
        char c = txt[i % n];
        while (j > 0 && c != pat[j])
            j = lps[j - 1];
        if (c == pat[j])
            j++;
        if (j == m) {
            result[count++] = i - m + 1;  
            j = lps[j - 1];                
        }
    }
    return count;
}

void printResult(const char *label, int count) {
    printf("%s: ", label);
    if (count == 0) {
        printf("Not Found\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        if (i > 0) printf(" ");
        printf("%d", result[i]);
    }
    printf("\n");
}

int main(void) {
    FILE *fp = fopen("input.txt", "r");
    int n, m, count;

    if (fp == NULL) {
        printf("Error: cannot open input.txt\n");
        return 1;
    }
    if (fgets(text, MAX, fp) == NULL || fgets(pattern, MAX, fp) == NULL) {
        printf("Error: invalid input\n");
        fclose(fp);
        return 1;
    }
    fclose(fp);

    trim(text);
    trim(pattern);
    n = (int)strlen(text);
    m = (int)strlen(pattern);

    computeLPS(pattern, m);

    count = kmpSearch(text, n, pattern, m, 0);
    printResult("Linear Matching", count);

    count = kmpSearch(text, n, pattern, m, 1);
    printResult("Circular Matching", count);

    return 0;
}