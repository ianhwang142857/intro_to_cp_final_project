/*
 * store.h -- definition of structs about linked list. 
 *
 * */
#include <stdlib.h>
#include <stdbool.h>
#ifndef STORE_H
#define STORE_H

typedef struct Store Store;
typedef struct Product Product;
typedef struct Batch Batch;
typedef struct Cart Cart;
typedef struct Item Item;

extern Store *store;

void init();
void add_batch(char *pid, char *name, int qty, int unit_cost);
bool update_price(char *pid, int price);
void set_promo(char *A, int N, char *B, int P);
void add_cart(char *cid);
void add_item(char *cid, char *pid, int qty);
bool print_receipt(char *cid);
bool print_result(char *pid);
void print_report();
void quit();

#endif
