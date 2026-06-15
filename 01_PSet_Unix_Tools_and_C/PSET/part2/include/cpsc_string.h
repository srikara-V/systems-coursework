#ifndef CPSC_STRING_H
#define CPSC_STRING_H

// search: 'man strlen' to see what function should do
size_t cpsc_strlen(const char* input);

// search: 'man strcmp' to see what function should do
int cpsc_strcmp(const char* src1, const char* src2);

// Locate the first occurrence of a character in the string.
// The char* returned is a pointer to the first occurrence of the character 'c' in the string s.
// search: 'man strchr' to see what function should do
char* cpsc_strchr(const char* src1, int c);

// search: 'man strstr' to see what function should do
char* cpsc_strstr(const char* haystack, const char* needle);

// search: 'man strcat' to see what function should do
// Note: Our 'string append' is going to be slightly different
//       than 'strcat'. 
//       I would like you to return a 'heap allocated' string
//       that appends both of src1 and src2 into a new buffer
char* cpsc_string_append(const char* src1, const char* src2);

// search: 'man strtok'
char* cpsc_strtok(char* str, const char* delimiters);

#endif
