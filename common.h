#ifndef COMMON_H
#define COMMON_H
#include <time.h>

#define ROLE_ADMIN  1
#define ROLE_MEMBER 2

typedef struct {
    int  id;
    char username[32];
    char password[32];
    char nama[64];
    int  role;          /* ROLE_ADMIN atau ROLE_MEMBER */
} User;

typedef struct {
    char id[16];
    char isbn[20];
    char title[80];
    char author[50];
    char category[30];
    int  year;
    int  stock;
} Book;

typedef struct {
    int    id;
    char   user[32];    /* username peminjam */
    char   book_id[16];
    time_t borrow;
    time_t due;
    int    returned;    /* 0 = masih dipinjam, 1 = sudah kembali */
} Transaction;

#endif