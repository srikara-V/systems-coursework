#include "dynamicstring.h"
// NOTE:
//      You are not allowed to include <string.h> in this file.

//  #include <stdio.h>
// You should not include output in your final version
// from these functions. It may be useful while debugging
// however to print out messages.
// Remember --your GDB however, it's a good idea to use a debugger!

size_t cpsc_strlen(const char* input){
  if (input == NULL) {
    return 0;
  }

  char *start = (char*)input;
  while (*input != '\0') {
    input++;
  }
  return input - start;   
}

dynamicstring_t* DynamicString_Create(const char* input){

	dynamicstring_t *str = (dynamicstring_t *)malloc(sizeof(dynamicstring_t));
	if (str == NULL) {
		return NULL;
	}

	str->length = cpsc_strlen(input);
	str->capacity = str->length * 2 + 1;
	str->buf = (char *)malloc(str->capacity * sizeof(char));
	if (str->buf == NULL) {
		free(str);
		return NULL;
	}
	for (size_t i = 0; i < str->length; i++) {
		str->buf[i] = input[i];
	}
	str->buf[str->length] = '\0';
	return str;
}

// Free's the dynamic string and free's the underlying memory of the dynamicstring_t.
int DynamicString_Free(dynamicstring_t* str){
	if (str == NULL) {
		return 1; // free(NULL) is no-op, so I'm assuming we would return success
	}
	free(str->buf);
	free(str);
	return 1;
}

// Retrieve the string length
size_t DynamicString_GetLength(dynamicstring_t* str){
	if (str == NULL) {
		return 0;
	}
	return str->length;
}

// Retrieve the string capacity
size_t DynamicString_GetCapacity(dynamicstring_t* str){
	if (str == NULL) {
		return 0;
	}
	return str->capacity;
}

// Get Character at a specific index
char DynamicString_Get(dynamicstring_t* str, int index){
	if (str == NULL || index < 0 || (size_t)index >= str->length) {
		return '\0';
	}
	return str->buf[index];
}

// Retrieve the string buffer
const char* DynamicString_GetCString(dynamicstring_t* str){
	if (str == NULL) {
		return NULL;
	}
	return str->buf;
}

// Set the string to a specific new string
void DynamicString_Set(dynamicstring_t* str, char* input){
	if (str == NULL || input == NULL) {
		return;
	}
	size_t old_length = str->length;
	str->length = cpsc_strlen(input);
	size_t old_capacity = str->capacity;
	if (str->capacity <= str->length) {
		str->capacity = str->length * 2 + 1;
		char *new_buf = (char *)realloc(str->buf, str->capacity * sizeof(char));
		if (new_buf == NULL) {
			str->capacity = old_capacity;
			str->length = old_length;
			return;
		}
		str->buf = new_buf;
	}
	for (size_t i = 0; i < str->length; i++) {
		str->buf[i] = input[i];
	}
	str->buf[str->length] = '\0';
}

// Append a single character to our dynamic string
int DynamicString_AppendChar(dynamicstring_t* str, char c){
	int result = 1; // Indicating success

	if (str == NULL) {
		return 0;
	}

	str->length += 1;
	if (str->capacity <= str->length) {
		str->capacity = str->length * 2 + 1;
		char *new_buf = (char *)realloc(str->buf, str->capacity * sizeof(char));
		if (new_buf == NULL) {
			str->length -= 1;
			return 0;
		}
		str->buf = new_buf;
	}
	str->buf[str->length - 1] = c;
	str->buf[str->length] = '\0';
	return result;
}

// Append a c-style string to our dynamic string
int DynamicString_AppendDynamicString(dynamicstring_t* str, const char* input){
	int result = 1; // Indicating success

	if (str == NULL) {
		return 0;
	}

	size_t input_length = cpsc_strlen(input);
	str->length += input_length;
	if (str->capacity <= str->length) {
		str->capacity = str->length * 2 + 1;
		char *new_buf = (char *)realloc(str->buf, str->capacity * sizeof(char));
		if (new_buf == NULL) {
			str->length -= input_length;
			return 0;
		}
		str->buf = new_buf;
	}
	size_t old_length = str->length - input_length;
	for (size_t i = old_length; i < str->length; i++) {
		str->buf[i] = input[i - old_length];
	}
	str->buf[str->length] = '\0';
	return result;
}

// Allocates a new 'string'
dynamicstring_t* DynamicString_NewStringFromSlice(dynamicstring_t* str, int start, int end){
	if (str == NULL || start < 0 || end > (int)str->length || start >= end) {
		return NULL;
	}
	dynamicstring_t *new_str = (dynamicstring_t *)malloc(sizeof(dynamicstring_t));
	if (new_str == NULL) {
		return NULL;
	}
	new_str->length = end - start;
	new_str->capacity = new_str->length * 2 + 1;
	new_str->buf = (char *)malloc(new_str->capacity * sizeof(char));
	if (new_str->buf == NULL) {
		free(new_str);
		return NULL;
	}
	for (int i = 0; i < new_str->length; i++) {
		new_str->buf[i] = str->buf[start + i];
	}
	new_str->buf[new_str->length] = '\0';
	return new_str;
}

int strchrfind(char src, const char *delimeters) {
	int index = 0;
	while (delimeters[index] != '\0') {
		if (src == delimeters[index]) {
			return 1;
		}
		index++;
	}
	return 0;
}

void free_split_result(dynamicstring_t*** array, int *size) {
	if (array == NULL || size == NULL) {
		return;
	}

	if (*array != NULL) {
		for (int i = 0; i < *size; i++) {
			DynamicString_Free((*array)[i]);
		}
		free(*array);
	}
	
	*array = NULL;
	*size = 0;
}

// Split a dynamic string into multiple dynamic strings that are returned in the output parameter.
int DynamicString_Split(dynamicstring_t* input, const char* delimeters, dynamicstring_t*** array, int* size){
	int result = 1; // Indicating success

	if (input == NULL || delimeters == NULL || array == NULL || size == NULL) {
		return 0;
	}

	free_split_result(array, size); // ensure output params are clean

	int index = 0;
	while (input->buf[index] != '\0') {
		while (input->buf[index] != '\0' && strchrfind(input->buf[index], delimeters)) {
			index++;
		}
		if (input->buf[index] == '\0') {
			break;
		}
		int start = index;
		while (input->buf[index] != '\0' && !strchrfind(input->buf[index], delimeters)) {
			index++;
		}
		int end = index;

		dynamicstring_t *new_str = DynamicString_NewStringFromSlice(input, start, end);
		if (new_str == NULL) {
			free_split_result(array, size);
			return 0;
		}

		dynamicstring_t **new_array = (dynamicstring_t **)realloc(*array, (*size + 1) * sizeof(dynamicstring_t *));
		if (new_array == NULL) {
			DynamicString_Free(new_str);
			free_split_result(array, size);
			return 0;
		}
		*array = new_array;
		(*array)[*size] = new_str;
		(*size)++;
	}
	
	return result;
}

