#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#define SIZE 4
typedef struct {
    char *a;
    int top, capacity;
} CharStack;
typedef struct {
    int *a;
    int top, capacity;
} IntStack;
void initChar(CharStack *s) {
    s->a = (char*)malloc(SIZE * sizeof(char));
    s->top = -1;
    s->capacity = SIZE;
}
void initInt(IntStack *s) {
    s->a = (int*)malloc(SIZE * sizeof(int));
    s->top = -1;
    s->capacity = SIZE;
}
void pushChar(CharStack *s, char x) {
    int old;
    if (s->top == s->capacity - 1) {
        old = s->capacity;
        s->capacity *= 2;
        s->a = (char*)realloc(s->a, s->capacity * sizeof(char));
        printf("Stack grew from %d to %d\n", old, s->capacity);
    }
    s->a[++s->top] = x;
}
void pushInt(IntStack *s, int x) {
    int old;
    if (s->top == s->capacity - 1) {
        old = s->capacity;
        s->capacity *= 2;
        s->a = (int*)realloc(s->a, s->capacity * sizeof(int));
        printf("Stack grew from %d to %d\n", old, s->capacity);
    }
    s->a[++s->top] = x;
}
void showChar(CharStack *s) {
    int i;
    printf("Stack: ");
    if (s->top == -1) printf("EMPTY");
    for (i = 0; i <= s->top; i++)
        printf("%c ", s->a[i]);
    printf("\n");
}
void showInt(IntStack *s) {
    int i;
    printf("Stack: ");
    if (s->top == -1) printf("EMPTY");
    for (i = 0; i <= s->top; i++)
        printf("%d ", s->a[i]);
    printf("\n");
}
int isp(char x) {
    if (x == '+' || x == '-') return 1;
    if (x == '*' || x == '/' || x == '%') return 2;
    if (x == '(') return 0;
    return -1;
}
int icp(char x) {
    if (x == '+' || x == '-') return 1;
    if (x == '*' || x == '/' || x == '%') return 2;
    if (x == '(') return 3;
    return -1;
}
int balanced(char exp[]) {
    int count = 0, i;
    for (i = 0; exp[i] != '\0'; i++) {
        if (exp[i] == '(') count++;
        else if (exp[i] == ')') {
            count--;
            if (count < 0) return 0;
        }
    }
    return count == 0;
}
int isOperator(char x) {
    return x == '+' || x == '-' || x == '*' || x == '/' || x == '%';
}
void postfix(char exp[], char post[]) {
    CharStack s;
    int i, j;
    char x;
    initChar(&s);
    j = 0;
    for (i = 0; exp[i] != '\0'; i++) {
        x = exp[i];
        if (isspace(x)) continue;
        if (isdigit(x)) {
            post[j++] = x;
            post[j++] = ' ';
        }
        else if (x == '(') pushChar(&s, x);
        else if (x == ')') {
            while (s.top != -1 && s.a[s.top] != '(') {
                post[j++] = s.a[s.top--];
                post[j++] = ' ';
            }
            s.top--;
        }
        else if (isOperator(x)) {
            while (s.top != -1 && isp(s.a[s.top]) >= icp(x)) {
                post[j++] = s.a[s.top--];
                post[j++] = ' ';
            }
            pushChar(&s, x);
        }
        printf("Token: %c\n", x);
        showChar(&s);
    }
    while (s.top != -1) {
        post[j++] = s.a[s.top--];
        post[j++] = ' ';
    }
    post[j] = '\0';
    free(s.a);
}
int evaluate(char post[]) {
    IntStack s;
    int i, a, b, r;
    char x;
    initInt(&s);
    for (i = 0; post[i] != '\0'; i++) {
        x = post[i];
        if (isspace(x)) continue;
        if (isdigit(x)) pushInt(&s, x - '0');
        else if (isOperator(x)) {
            b = s.a[s.top--];
            a = s.a[s.top--];
            r = 0;
            if (x == '+') r = a + b;
            if (x == '-') r = a - b;
            if (x == '*') r = a * b;
            if (x == '/') r = a / b;
            if (x == '%') r = a % b;
            pushInt(&s, r);
        }
        printf("Token: %c\n", x);
        showInt(&s);
    }
    r = s.a[s.top];
    free(s.a);
    return r;
}
void prefix(char exp[], char pre[]) {
    char rev[200], post[400];
    int i, j, k;
    strcpy(rev, exp);
    j = strlen(rev) - 1;
    while (j >= 0 && isspace(rev[j])) j--;
    rev[j + 1] = '\0';
    for (i = 0, j = strlen(rev) - 1; i < j; i++, j--) {
        char temp = rev[i];
        rev[i] = rev[j];
        rev[j] = temp;
    }
    for (i = 0; rev[i] != '\0'; i++) {
        if (rev[i] == '(') rev[i] = ')';
        else if (rev[i] == ')') rev[i] = '(';
    }
    postfix(rev, post);
    j = strlen(post) - 1;
    while (j >= 0 && isspace(post[j])) j--;
    k = 0;
    for (i = j; i >= 0; i--) {
        if (!isspace(post[i])) {
            pre[k++] = post[i];
            pre[k++] = ' ';
        }
    }
    pre[k] = '\0';
}
int main() {
    char exp[100], post[200], pre[200];
    int result;
    printf("Enter expression: ");
    fgets(exp, sizeof(exp), stdin);
    if (!balanced(exp)) {
        printf("Unbalanced parentheses!\n");
        return 0;
    }
    printf("\nINFIX TO POSTFIX\n");
    postfix(exp, post);
    printf("\nPostfix: %s\n", post);
    printf("\nPOSTFIX EVALUATION\n");
    result = evaluate(post);
    printf("\nResult = %d\n", result);
    printf("\nINFIX TO PREFIX\n");
    prefix(exp, pre);
    printf("\nPrefix: %s\n", pre);
    return 0;
}

