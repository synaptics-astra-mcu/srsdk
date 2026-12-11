/**
* SPDX-License-Identifier: Apache-2.0
*
* Copyright 2025 Synaptics Incorporated
*
* Licensed under the Apache License, Version 2.0 (the "License");
* you may not use this file except in compliance with the License.
* You may obtain a copy of the License at
*
*     http://www.apache.org/licenses/LICENSE-2.0
*
* Unless required by applicable law or agreed to in writing, software
* distributed under the License is distributed on an "AS IS" BASIS,
* WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
* See the License for the specific language governing permissions and
* limitations under the License.
*/

/*
 * Copyright (c) 2017-2018 Arm Limited
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */


/**
 *  @brief  Override functions to semihosting / non semihosting support
 *
 *	see explanation here
 *	https://developer.arm.com/documentation/101754/0620/armlink-Reference/Accessing-and-Managing-Symbols-with-armlink/Use-of--Super---and--Sub---to-patch-symbol-definitions
 *
 *
 */

#if REMOVE_SEMIHOSTING_USAGE

#if defined(__ARMCC_VERSION)
#include <rt_sys.h>
#include <rt_misc.h>

/* errno support */
int *__aeabi_errno_addr(void) {
    static int errno_storage;
    return &errno_storage;
}

/* locale support (REQUIRED for printf float) */
void *__rt_locale(void) {
    static struct {
        int locale[4];
    } locale_data = {0};
    return &locale_data;
}

#define LOCAL_HEAP_SIZE (16 * 1024)
static unsigned char local_heap[LOCAL_HEAP_SIZE];
struct __heap_descriptor {
    void *base;
    void *limit;
};

struct __heap_descriptor __rt_heap_descriptor(void) {
    struct __heap_descriptor desc;
    desc.base  = local_heap;
    desc.limit = local_heap + LOCAL_HEAP_SIZE;
    return desc;
}

FILEHANDLE $Sub$$_sys_open(const char *name, int openmode){
    return 1;
}

int $Sub$$_sys_close(FILEHANDLE fh){
    return 0;
}

int $Sub$$_sys_write(FILEHANDLE fh, const unsigned char *buf, unsigned len, int mode){
    return 0;
}

int $Sub$$_sys_read(FILEHANDLE fh, unsigned char *buf, unsigned len, int mode){
    return -1;
}

void $Sub$$_ttywrch(int ch){
}

int $Sub$$_sys_seek(FILEHANDLE fh, long pos){
    return -1;
}

void $Sub$$_sys_exit(int return_code) {
    while (1)
        ;
}
#endif /* __ARMCC_VERSION */

#if defined(__GNUC__) && !defined(__clang__)
#include <sys/stat.h>
int _close(int file) { return -1; }
int _fstat(int file, struct stat *st) { st->st_mode = S_IFCHR;return 0; }
int _isatty(int file) { return 1; }
int _lseek(int file, int ptr, int dir) { return 0; }
int _read(int file, char *ptr, int len) { return 0; }
int _write(int file, char *ptr, int len) { return 0; }
int _getpid() { return  1; }
int _kill(int pid, int sig) { return 0; }
#endif /* __GNUC__ */
#endif /* REMOVE_SEMIHOSTING_USAGE */

#if defined(__clang__) && !defined(__ARMCC_VERSION)
#include <unistd.h>
#include <errno.h>
#include <stddef.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <sys/reent.h>
#include "cmsis_compiler.h"
#include <stddef.h>  /* For size_t definition */

#include <sys/stat.h>
int _close(int file) { return -1; }
int _fstat(int file, struct stat *st) { st->st_mode = S_IFCHR;return 0; }
int _isatty(int file) { return 1; }
int _lseek(int file, int ptr, int dir) { return 0; }
int _read(int file, char *ptr, int len) { return 0; }
int _getpid() { return  1; }
int _kill(int pid, int sig) { return 0; }

/* Simple infinite-loop exit — required by abort() */
void _exit(int status) {
    (void)status;
    while (1);   /* stay here forever */
}

/* Basic heap extension for malloc() */
extern char __end__;         /* linker symbol: end of BSS */
extern char __HeapLimit__;   /* optional, if defined in linker script */
static char *heap_end = NULL;

void* _sbrk(ptrdiff_t incr) {
    if (heap_end == 0)
        heap_end = &__end__;
    char *prev = heap_end;
    char *new_end = heap_end + incr;

#ifdef __HeapLimit__
    if (new_end > &__HeapLimit__) {
        errno = ENOMEM;
        return (void *)-1;
    }
#endif

    heap_end = new_end;
    return (void *)prev;
}

/* C++ runtime support functions for embedded systems with -nostdlib */
void _fini(void) {
}
/* Custom memset implementation safe for LLVM embedded systems */
void* llvm_safe_memset(void* dest, int value, size_t count) {
    if (dest == NULL || count == 0) {
        return dest;
    }

    unsigned char* ptr = (unsigned char*)dest;
    unsigned char val = (unsigned char)value;

    /* Use volatile to prevent compiler optimizations */
    for (volatile size_t i = 0; i < count; i++) {
        ptr[i] = val;
    }
    return dest;
}

void* __wrap_memset(void* dest, int value, size_t count) {
    return llvm_safe_memset(dest, value, count);
}

void __wrap___aeabi_memset(void *dest, size_t n, int c) {
    llvm_safe_memset(dest, c, n);
}

void __wrap___aeabi_memset_alias(void *dest, int c, size_t n) {
    llvm_safe_memset(dest, c, n);
}

void __wrap___aeabi_memclr4(void *dest, size_t n) {
    llvm_safe_memset(dest, 0, n);
}


/* Simple semihosting write function for debug output */
#define DHCSR_ADDR      (0xE000EDF0UL)   /* Debug Halting Control & Status Register */
#define C_DEBUGEN_MASK  (1UL << 0)       /* Bit 0: Debugger connected flag */

#define ITM_BASE        (0xE0000000UL)
#define ITM_PORT0       (*(volatile uint32_t *)(ITM_BASE + 0x000))
#define ITM_TCR         (*(volatile uint32_t *)(ITM_BASE + 0xE80))
#define ITM_TER         (*(volatile uint32_t *)(ITM_BASE + 0xE00))

static inline int debugger_attached(void)
{
    return (*(volatile uint32_t *)DHCSR_ADDR & C_DEBUGEN_MASK) != 0;
}

static void semihosting_write(const char *str)
{
    if (!str || !debugger_attached())
        return;

    /* Safe path: semihosting fallback (chunked) */
    const size_t CHUNK_SIZE = 256;
    char buf[CHUNK_SIZE + 1];
    size_t i = 0;

    while (str[i])
    {
        size_t n = 0;
        while (n < CHUNK_SIZE && str[i + n])
        {
            buf[n] = str[i + n];
            n++;
        }
        buf[n] = '\0';

        register int r0 __asm__("r0") = 0x04;          // SYS_WRITE0
        register const char *r1 __asm__("r1") = buf;
        __asm__ volatile("bkpt #0xAB" : : "r"(r0), "r"(r1) : "memory");

        i += n;

        /* Throttle for OpenOCD keep_alive (tune down if needed) */
        for (volatile int d = 0; d < 20000; d++);
        fflush(stdout);
    }
}


/* Safe string copy function */
static void safe_strcpy(char *dest, const char *src, size_t max_len) {
    if (!dest || !src || max_len == 0) return;
    size_t i = 0;
    while (src[i] && i < (max_len - 1)) {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

ssize_t _write(int fd, const void *ptr, size_t len) {
    if (!ptr || len == 0) return 0;

    /* Prepare semihosting arguments */
    struct {
        int fd;
        const char *ptr;
        int len;
    } args = { fd, ptr, len };

    register int r0 __asm("r0") = 0x05;
    register void *r1 __asm("r1") = &args;

    __asm volatile("bkpt 0xAB" : : "r"(r0), "r"(r1) : "memory");

    return len;
}

/* Helper function to get string length */
static size_t safe_strlen(const char *str) {
    size_t len = 0;
    if (str) {
        while (str[len] != '\0') len++;
    }
    return len;
}

/* Helper function to reverse a string */
static void reverse_string(char *str, int length) {
    int start = 0;
    int end = length - 1;
    while (start < end) {
        char temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

/* Convert integer to string with base and case support */
static int int_to_string(unsigned long long val, char *str, int base, int uppercase, int is_signed, long long signed_val) {
    int i = 0;
    int is_negative = 0;
    const char *digits = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";

    /* Handle signed negative numbers */
    if (is_signed && signed_val < 0) {
        is_negative = 1;
        val = (unsigned long long)(-signed_val);
    }
    if (val == 0) {
        str[i++] = '0';
        str[i] = '\0';
        return i;
    }
    while (val != 0) {
        int rem = val % base;
        str[i++] = digits[rem];
        val = val / base;
    }
    if (is_negative) {
        str[i++] = '-';
    }
    str[i] = '\0';
    reverse_string(str, i);
    
    return i;
}

/* Simple floating point to string conversion */
static int float_to_string(double val, char *str, int precision, char format_type) {
    int written = 0;
    
    /* Handle special cases */
    if (val != val) { /* NaN check */
        str[0] = 'n'; str[1] = 'a'; str[2] = 'n'; str[3] = '\0';
        return 3;
    }

    /* Handle negative */
    if (val < 0) {
        str[written++] = '-';
        val = -val;
    }

    /* Handle infinity */
    if (val > 1e308) {
        str[written++] = 'i'; str[written++] = 'n'; str[written++] = 'f';
        str[written] = '\0';
        return written;
    }

    /* Set default precision */
    if (precision < 0) {
        precision = (format_type == 'f') ? 6 : 6;
    }

    /* Handle %g format - choose between %f and %e */
    if (format_type == 'g' || format_type == 'G') {
        if (val >= 1e-4 && val < 1e6) {
            format_type = (format_type == 'G') ? 'F' : 'f';
        } else {
            format_type = (format_type == 'G') ? 'E' : 'e';
        }
    }

    if (format_type == 'e' || format_type == 'E') {
        /* Scientific notation */
        int exponent = 0;
        if (val != 0) {
            while (val >= 10.0) {
                val /= 10.0;
                exponent++;
            }
            while (val < 1.0) {
                val *= 10.0;
                exponent--;
            }
        }
        /* Format mantissa */
        unsigned long long int_part = (unsigned long long)val;
        str[written++] = '0' + int_part;
        str[written++] = '.';
        val -= int_part;
        for (int i = 0; i < precision; i++) {
            val *= 10.0;
            int digit = (int)val;
            str[written++] = '0' + digit;
            val -= digit;
        }
        /* Add exponent */
        str[written++] = (format_type == 'E') ? 'E' : 'e';
        if (exponent >= 0) {
            str[written++] = '+';
        } else {
            str[written++] = '-';
            exponent = -exponent;
        }
        if (exponent < 10) {
            str[written++] = '0';
        }
        char exp_str[8];
        int exp_len = int_to_string(exponent, exp_str, 10, 0, 0, 0);
        for (int i = 0; i < exp_len; i++) {
            str[written++] = exp_str[i];
        }
    } else {
        /* Fixed point notation (%f) */

        /* Handle integer part */
        unsigned long long int_part = (unsigned long long)val;
        char int_str[32];
        int int_len = int_to_string(int_part, int_str, 10, 0, 0, 0);
        
        for (int i = 0; i < int_len; i++) {
            str[written++] = int_str[i];
        }
        
        /* Add decimal point and fractional part */
        if (precision > 0) {
            str[written++] = '.';
            
            double frac_part = val - int_part;
            for (int i = 0; i < precision; i++) {
                frac_part *= 10.0;
                int digit = (int)frac_part;
                if (digit > 9) digit = 9; // Clamp to prevent overflow
                str[written++] = '0' + digit;
                frac_part -= digit;
            }
        }
    }
    str[written] = '\0';
    return written;
}

/* Parse width and precision from format string */
static const char* parse_format_spec(const char *format, int *width, int *precision, int *flags) {
    *width = 0;
    *precision = -1;
    *flags = 0;
    /* Skip flags (-, +, #, 0, space) - simplified */
    while (*format == '-' || *format == '+' || *format == '#' || *format == '0' || *format == ' ') {
        if (*format == '0') *flags |= 1; /* Zero padding flag */
        format++;
    }
    /* Parse width */
    while (*format >= '0' && *format <= '9') {
        *width = (*width * 10) + (*format - '0');
        format++;
    }
    /* Parse precision */
    if (*format == '.') {
        format++;
        *precision = 0;
        while (*format >= '0' && *format <= '9') {
            *precision = (*precision * 10) + (*format - '0');
            format++;
        }
    }
    return format;
}

/* Pad string with spaces or zeros */
static int pad_string(char *dest, const char *src, int src_len, int width, int zero_pad, int left_align) {
    int written = 0;
    int pad_len = width - src_len;

    if (pad_len <= 0) {
        /* No padding needed */
        for (int i = 0; i < src_len; i++) {
            dest[written++] = src[i];
        }
        return written;
    }

    if (left_align) {
        /* Left aligned: string first, then padding */
        for (int i = 0; i < src_len; i++) {
            dest[written++] = src[i];
        }
        for (int i = 0; i < pad_len; i++) {
            dest[written++] = ' ';
        }
    } else {
        /* Right aligned: padding first, then string */
        char pad_char = zero_pad ? '0' : ' ';
        for (int i = 0; i < pad_len; i++) {
            dest[written++] = pad_char;
        }
        for (int i = 0; i < src_len; i++) {
            dest[written++] = src[i];
        }
    }
    return written;
}

/* Enhanced vsnprintf implementation */
static int safe_vsnprintf(char *str, size_t size, const char *format, va_list args) {
    int written = 0;
    const char *p = format;
    char temp_buf[32];

    if (!str || size == 0) return 0;
    /* Track if the format itself ends with newline */
    int format_ends_with_nl = 0;
    size_t fmt_len = 0;
    while (format[fmt_len] != '\0') fmt_len++;
    if (fmt_len > 0 && format[fmt_len - 1] == '\n') {
        format_ends_with_nl = 1;
    }

    while (*p != '\0' && written < (int)size - 1) {
        if (*p == '%') {
            p++;
            if (*p == '\0') break;

            /* Handle %% */
            if (*p == '%') {
                str[written++] = '%';
                p++;
                continue;
            }

            /* Parse format specification */
            int width = 0, precision = -1, flags = 0;
            p = parse_format_spec(p, &width, &precision, &flags);

            /* Handle length modifiers (l, ll, etc.) */
            int is_long = 0, is_long_long = 0;
            if (*p == 'l') {
                is_long = 1;
                p++;
                if (*p == 'l') {
                    is_long_long = 1;
                    p++;
                }
            }

            /* Handle format specifiers */
            if (*p == 's') {
                const char *s = va_arg(args, const char *);
                if (s == NULL) s = "(null)";
                int len = safe_strlen(s);
                
                if (precision >= 0 && len > precision) {
                    len = precision;
                }
                
                if (width > 0) {
                    char padded[256];
                    int padded_len = pad_string(padded, s, len, width, 0, 0);
                    for (int i = 0; i < padded_len && written < (int)size - 1; i++) {
                        str[written++] = padded[i];
                    }
                } else {
                    for (int i = 0; i < len && written < (int)size - 1; i++) {
                        str[written++] = s[i];
                    }
                }
            }
            else if (*p == 'd' || *p == 'i') {
                long long val;
                if (is_long_long) {
                    val = va_arg(args, long long);
                } else if (is_long) {
                    val = va_arg(args, long);
                } else {
                    val = va_arg(args, int);
                }

                int len = int_to_string((unsigned long long)(val < 0 ? -val : val),
                                        temp_buf, 10, 0, 1, val);

                if (width > 0) {
                    char padded[64];
                    int padded_len = pad_string(padded, temp_buf, len, width, (flags & 1), 0);
                    for (int i = 0; i < padded_len && written < (int)size - 1; i++) {
                        str[written++] = padded[i];
                    }
                } else {
                    for (int i = 0; i < len && written < (int)size - 1; i++) {
                        str[written++] = temp_buf[i];
                    }
                }
            }
            else if (*p == 'u') {
                unsigned long long val;
                if (is_long_long) {
                    val = va_arg(args, unsigned long long);
                } else if (is_long) {
                    val = va_arg(args, unsigned long);
                } else {
                    val = va_arg(args, unsigned int);
                }

                int len = int_to_string(val, temp_buf, 10, 0, 0, 0);

                if (width > 0) {
                    char padded[64];
                    int padded_len = pad_string(padded, temp_buf, len, width, (flags & 1), 0);
                    for (int i = 0; i < padded_len && written < (int)size - 1; i++) {
                        str[written++] = padded[i];
                    }
                } else {
                    for (int i = 0; i < len && written < (int)size - 1; i++) {
                        str[written++] = temp_buf[i];
                    }
                }
            }
            else if (*p == 'x' || *p == 'X') {
                unsigned long long val;
                if (is_long_long) {
                    val = va_arg(args, unsigned long long);
                } else if (is_long) {
                    val = va_arg(args, unsigned long);
                } else {
                    val = va_arg(args, unsigned int);
                }

                int len = int_to_string(val, temp_buf, 16, (*p == 'X'), 0, 0);
                
                if (width > 0) {
                    char padded[64];
                    int padded_len = pad_string(padded, temp_buf, len, width, (flags & 1), 0);
                    for (int i = 0; i < padded_len && written < (int)size - 1; i++) {
                        str[written++] = padded[i];
                    }
                } else {
                    for (int i = 0; i < len && written < (int)size - 1; i++) {
                        str[written++] = temp_buf[i];
                    }
                }
            }
            else if (*p == 'p') {
                /* Pointer formatting - treat as hex with 0x prefix */
                void *ptr = va_arg(args, void *);
                unsigned long long val = (unsigned long long)(uintptr_t)ptr;
                
                if (written < (int)size - 1) str[written++] = '0';
                if (written < (int)size - 1) str[written++] = 'x';
                
                int len = int_to_string(val, temp_buf, 16, 0, 0, 0);
                for (int i = 0; i < len && written < (int)size - 1; i++) {
                    str[written++] = temp_buf[i];
                }
            }
            else if (*p == 'c') {
                char c = (char)va_arg(args, int);
                if (written < (int)size - 1) {
                    str[written++] = c;
                }
            }
            else if (*p == 'o') {
                /* Octal support */
                unsigned long long val;
                if (is_long_long) {
                    val = va_arg(args, unsigned long long);
                } else if (is_long) {
                    val = va_arg(args, unsigned long);
                } else {
                    val = va_arg(args, unsigned int);
                }
                
                int len = int_to_string(val, temp_buf, 8, 0, 0, 0);
                for (int i = 0; i < len && written < (int)size - 1; i++) {
                    str[written++] = temp_buf[i];
                }
            }
            else if (*p == 'f' || *p == 'F') {
                /* Fixed point floating point */
                double val = va_arg(args, double);
                char float_buf[64];
                int len = float_to_string(val, float_buf, precision, 'f');
                
                if (width > 0) {
                    char padded[128];
                    int padded_len = pad_string(padded, float_buf, len, width, (flags & 1), 0);
                    for (int i = 0; i < padded_len && written < (int)size - 1; i++) {
                        str[written++] = padded[i];
                    }
                } else {
                    for (int i = 0; i < len && written < (int)size - 1; i++) {
                        str[written++] = float_buf[i];
                    }
                }
            }
            else if (*p == 'e' || *p == 'E') {
                /* Scientific notation */
                double val = va_arg(args, double);
                char float_buf[64];
                int len = float_to_string(val, float_buf, precision, *p);
                
                if (width > 0) {
                    char padded[128];
                    int padded_len = pad_string(padded, float_buf, len, width, (flags & 1), 0);
                    for (int i = 0; i < padded_len && written < (int)size - 1; i++) {
                        str[written++] = padded[i];
                    }
                } else {
                    for (int i = 0; i < len && written < (int)size - 1; i++) {
                        str[written++] = float_buf[i];
                    }
                }
            }
            else if (*p == 'g' || *p == 'G') {
                /* General floating point (chooses %f or %e) */
                double val = va_arg(args, double);
                char float_buf[64];
                int len = float_to_string(val, float_buf, precision, *p);

                if (width > 0) {
                    char padded[128];
                    int padded_len = pad_string(padded, float_buf, len, width, (flags & 1), 0);
                    for (int i = 0; i < padded_len && written < (int)size - 1; i++) {
                        str[written++] = padded[i];
                    }
                } else {
                    for (int i = 0; i < len && written < (int)size - 1; i++) {
                        str[written++] = float_buf[i];
                    }
                }
            }
            else {
                /* Unknown format specifier, just copy it */
                if (written < (int)size - 1) {
                    str[written++] = '%';
                }
                if (written < (int)size - 1) {
                    str[written++] = *p;
                }
            }
            p++;
        } else {
            str[written++] = *p++;
        }
    }

    /* Normalization to match GCC/LLVM behavior for trailing '\n' --- */
if (format_ends_with_nl) {
    if (written > 0 && str[written - 1] != '\n') {
        /* Need a '\n' but ran out of room? overwrite the last byte safely. */
        if (written >= (int)size - 1) {
            /* Buffer is full: force "\n\0" at tail */
            str[size - 2] = '\n';
            str[size - 1] = '\0';
            written = (int)size - 1;
        } else {
            /* Have room: append '\n' and keep NUL */
            str[written++] = '\n';
            str[written]   = '\0';
        }
    }
}


    if (size > 0) {
        str[written] = '\0';
    }
    return written;
}

/* Fixed printf implementation */
int __wrap_printf(const char *format, ...) {
    if (!format) return 0;
    va_list args;
    va_start(args, format);
    static char output_buffer[1024];
    int len = safe_vsnprintf(output_buffer, sizeof(output_buffer), format, args);
    va_end(args);
     if (len > 0) {
        /* If buffer was filled completely, ensure last char before null is newline */
        if (len >= (int)sizeof(output_buffer) - 1) {
            /* Buffer is full - force newline at second-to-last position */
            len = sizeof(output_buffer) - 1;
            if (output_buffer[len - 1] != '\n') {
                output_buffer[len - 1] = '\n';
            }
            output_buffer[len] = '\0';
        }
        /* Otherwise, add newline only if missing and there's room */
        else if (output_buffer[len - 1] != '\n') {
            if (len < (int)sizeof(output_buffer) - 1) {
                output_buffer[len++] = '\n';
                output_buffer[len] = '\0';
            }
        }
    }
    if (len > 0) {
#if REMOVE_SEMIHOSTING_USAGE
        _write(STDOUT_FILENO, output_buffer, len);
#else
        semihosting_write(output_buffer);
#endif
    }
    return len;
}

/* Fixed snprintf wrapper */
int __wrap_snprintf(char *str, size_t size, const char *format, ...) {
    va_list args;
    va_start(args, format);
    int ret = safe_vsnprintf(str, size, format, args);
    va_end(args);
    return ret;
}

/* Fixed vsnprintf wrapper */
int __wrap_vsnprintf(char *str, size_t size, const char *format, va_list ap) {
    return safe_vsnprintf(str, size, format, ap);
}
#endif /* __clang__ */
