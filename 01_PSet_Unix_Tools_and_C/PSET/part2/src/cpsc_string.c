// @file: ./src/cpsc_string.c

#include <stdlib.h> // Included for malloc/free and NULL

// Include the declarations of our string functions
#include "cpsc_string.h"

size_t cpsc_strlen(const char* input){
  // TODO IMPLEMENT
  if (input == NULL) {
    return 0;
  }

  char *start = (char*)input;
  while (*input != '\0') {
    input++;
  }
  return input - start;   
}

int cpsc_strcmp(const char* src1, const char* src2){
  // TODO IMPLEMENT
  if (src1 == NULL) {
    src1 = "";
  }

  if (src2 == NULL) {
    src2 = "";
  }

  while (*src1 != '\0' && *src2 != '\0') {
    if (*src1 != *src2) {
      return (*src1 - *src2);
    }
    src1++;
    src2++;
  }
  return (*src1 - *src2);
}

char* cpsc_strchr(const char* src1, int c){
  // TODO IMPLEMENT
  if (src1 == NULL) {
    return NULL;
  }

  while (1) {
    if (*src1 == (char)c) {
      return (char*)src1;
    }
    if (*src1 == '\0') {
      break;
    }
    src1++;
  }
  if ((char)c == '\0') {
    return (char*)src1;
  }
  return NULL;
}

char* cpsc_strstr(const char* haystack, const char* needle){
  // TODO IMPLEMENT
  if (haystack == NULL || needle == NULL) {
    return NULL;
  }

  if (*needle == '\0') {
    return (char*)haystack;
  }
  while (*haystack != '\0') {
    char *h = (char*)haystack;
    char *n = (char*)needle;
    while (*h == *n) {
      h++;
      n++;
      if (*n == '\0') {
        return (char*)haystack;
      }
      if (*h == '\0') {
        break;
      }
    }
    haystack++;
  }
  return NULL;
}

char* cpsc_string_append(const char* src1, const char* src2){
  // TODO IMPLEMENT
  if (src1 == NULL) {
    src1 = "";
  }
  if (src2 == NULL) {
    src2 = "";
  }

  char *result = malloc(cpsc_strlen(src1) + cpsc_strlen(src2) + 1);
  if (result == NULL) {
    return NULL;
  }
  char *start = result;
  while (*src1 != '\0') {
    *(result++) = *(src1++);
  }
  while (*src2 != '\0') {
    *(result++) = *(src2++);
  }
  *result = '\0';
  return start;
}

char* cpsc_strtok(char* str, const char* delimiters){
  // TODO IMPLEMENT
  static char *saved;
  if (str != NULL) {
    saved = str;
  }

  if (saved == NULL) {
    return NULL;
  }

  while (*saved != '\0' && cpsc_strchr(delimiters, *saved) != NULL) {
    saved++;
  }

  if (*saved == '\0') {
    saved = NULL;
    return NULL;
  }
  
  char *token = saved;
  while (*saved != '\0' && cpsc_strchr(delimiters, *saved) == NULL) {
    saved++;
  }
  if (*saved != '\0') {
    *saved = '\0';
    saved++;
  } else {
    saved = NULL;
  }
  return token;
}
