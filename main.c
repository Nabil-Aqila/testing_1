/* Program utama: inisialisasi semua modul, lalu masuk menu utama */
#include "user.h"
#include "book.h"
#include "transaction.h"
#include "menu.h"

int main(void) {
    user_init();
    book_init();
    transaction_init();
    menu_utama();
    return 0;
}