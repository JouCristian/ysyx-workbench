#include <am.h>
#include <klib.h>
#include <klib-macros.h>
#include <stdarg.h>

#if !defined(__ISA_NATIVE__) || defined(__NATIVE_USE_KLIB__)

int printf(const char *fmt, ...) {
  panic("Not implemented");
}

static char *print_uint(char *p, unsigned int num, int base, bool uppercase) {
	char buf[32];
	int i = 0;
	const char *digits_low = "0123456789abcdef";
	const char *digits_up = "0123456789ABCDEF";
	if(num == 0) {
		*p++ = '0';
		return p;
	}
	if(uppercase) {
		while(num > 0) {
			buf[i++] = digits_up[num % base];
			num /= base;
		}
	}
	else {
		while(num > 0) {
			buf[i++] = digits_low[num % base];
			num /= base;
		}
	}
	while(i > 0) *p++ = buf[--i];
	return p;
}

int vsprintf(char *out, const char *fmt, va_list ap) {
	char *p = out;
	while(*fmt != '\0') {
		if(*fmt == '%') {
			fmt++;
			switch(*fmt) {
				case 's': {
					const char *s = va_arg(ap,const char *);
					if(s == NULL) s = "(null)";
					while(*s != '\0') *p++ = *s++;
					break;
				}
				case 'd': {
					const int val = va_arg(ap,int);
			      		unsigned int uval;
					if(val < 0) {
						*p++ = '-';
						uval = (unsigned int)(-(val + 1)) + 1u;
					} else {
						uval = (unsigned int)val;
					}
					p = print_uint(p,uval,10,true);
					break;
				}
				case 'u': {
					unsigned int uval = va_arg(ap,unsigned int);
			      		p = print_uint(p,uval,10,true);
					break;
				}
				case 'x': {
					unsigned int uval = va_arg(ap,unsigned int);
					p = print_uint(p,uval,16,false);
					break;
				}
				case 'X': {
					unsigned int uval = va_arg(ap,unsigned int);
					p = print_uint(p,uval,16,true);
					break;
				}
				case 'c': {
					char c = (char)va_arg(ap,int);
			      		*p++ = c;
					break;
				}
				case '%': {
					*p++ = '%';
			      		break;
				}
				case '\0': {
					*p = '\0';
			     		return p - out;
				}
				default: {
					*p++ = '%';
			       		*p++ = *fmt;
					break;
				}
			}
			fmt++;
		}
		else {
			*p++ = *fmt++;
		}
	}
	*p = '\0';
	return p - out;
}

int sprintf(char *out, const char *fmt, ...) {
	va_list ap;
	va_start(ap,fmt);
	int ret = vsprintf(out,fmt,ap);
	va_end(ap);
	return ret;
}

int snprintf(char *out, size_t n, const char *fmt, ...) {
  panic("Not implemented");
}

int vsnprintf(char *out, size_t n, const char *fmt, va_list ap) {
  panic("Not implemented");
}

#endif
