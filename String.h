#ifndef String_h
#define String_h

void join(char *result, char arr[][10], int n, const char *sep);
void trim(char *str);
void toUpper(char *str);
void toLower(char *str);
void replace(char *str, const char *search, const char *replace);
void capitalize(char *str);
void swapcase(char *str);
int find(const char *str, const char *substr);
int count(const char *str, const char *substr)

#endif 