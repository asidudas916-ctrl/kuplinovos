#ifndef KUPOS_TYPES_H
#define KUPOS_TYPES_H

typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;
typedef signed int     i32;
typedef unsigned int   usize;

#define KUPOS_NULL ((void *)0)
#define KUPOS_ARRAY_LEN(a) (sizeof(a) / sizeof((a)[0]))

#endif
