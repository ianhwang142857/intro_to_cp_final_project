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

void init(int next_batch_id);
void add_product(char *pid, char *name, int value);
void add_batch(char *pid, char *name, int qty, int unit_cost, int bid);
bool update_price(char *pid, int price);
void set_promo(char *A, int N, char *B, int P);
void set_totals(int revenue, int cogs, int gift_cost);
void add_cart(char *cid);
int add_item(char *cid, char *pid, int qty);
char *print_receipt(char *cid);
bool print_result(char *pid);
void print_report();
bool save(char *file);
void quit();

#endif
