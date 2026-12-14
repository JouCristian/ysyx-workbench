#include <klib.h>
#include <klib-macros.h>
#include <stdint.h>

#if !defined(__ISA_NATIVE__) || defined(__NATIVE_USE_KLIB__)

size_t strlen(const char *s) {
	size_t len = 0;
	while(*s != '\0') {
		len++;
		s++;
	}
	return len;
}

char *strcpy(char *dst, const char *src) {
	char *start = dst;
	while(*src != '\0') {
		*dst++ = *src++;
	}
	*dst = '\0';
	return start;
}

char *strncpy(char *dst, const char *src, size_t n) {
	char *start = dst;
	bool sign = false;
	for(size_t i = 0; i < n; i++) {
		if(*src == '\0') sign = true;
		*dst++ = sign ? '\0' : *src++;
	}
	return start;
}

char *strcat(char *dst, const char *src) {
	strcpy(dst + strlen(dst), src);
	return dst;
}

int strcmp(const char *s1, const char *s2) {
	while(*s1 == *s2 && *s1 != '\0') {
		s1++;
		s2++;
	}
	return (unsigned char)*s1 - (unsigned char)*s2;
}

int strncmp(const char *s1, const char *s2, size_t n) {
	for(size_t i = 0; i < n; i++) {
		unsigned char a = (unsigned char)s1[i];
		unsigned char b = (unsigned char)s2[i];
		if(a != b || a == '\0') return a - b;
	}
	return 0;
}

void *memset(void *s, int c, size_t n) {
	unsigned char *p = s;
	for(size_t i = 0; i < n; i++)
		*p++ = (unsigned char)c;
	return s;
}

void *memmove(void *dst, const void *src, size_t n) {
	unsigned char *p = dst;
	const unsigned char *s = src;
	if((uintptr_t)dst > (uintptr_t)src) {
		for(size_t i = n; i > 0; i--)
			p[i-1] = s[i-1];
	}
	else if((uintptr_t)dst < (uintptr_t)src) {
		for(size_t i = 0; i < n; i++)
			p[i] = s[i];
	}
	return dst;
}

void *memcpy(void *out, const void *in, size_t n) {
	unsigned char *p = out;
	const unsigned char *s = in;
	for(size_t i = 0; i < n; i++)
		*p++ = *s++;
	return out;
}

int memcmp(const void *s1, const void *s2, size_t n) {
	const unsigned char *p1 = s1;
	const unsigned char *p2 = s2;
	for(size_t i = 0; i < n; i++) {
		if(p1[i] != p2[i]) return p1[i] - p2[i];
	}
	return 0;
}

#endif
