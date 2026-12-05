#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "store.h"

struct Store{
	int next_batch_id, revenue, cogs, gift_cost;
	struct Product *phd;
	struct Cart *chd;
	char *A, *B;
	int N, P;
};

struct Product{
	char *pid, *name;
	int stock, price, value;
	struct Batch *bhd, *btl;
	struct Product *nxt;
};

struct Batch{
	int qty, unit_cost, bid;
	struct Batch *nxt;
};

struct Cart{
	char *cid;
	Item *ihd;
	struct Cart *nxt;
};

struct Item{
	char *pid;
	int qty;
	struct Item *nxt; 
};

Store *store = NULL;

void init(){
	store = malloc(sizeof(Store));
	store->next_batch_id = 1, store->revenue = 0, store->cogs=0, store->gift_cost=0;
	store->phd = NULL; 
	store->chd = NULL;
	store->A = NULL, store->B = NULL;
	store->N = 0, store->P = 100;
}

static Product* find_product(char *pid){
	Product *p = store->phd;
	if(p==NULL) return NULL;
	if(strcmp(pid, p->pid)<0) return NULL;
	while(p!=NULL && p->nxt!=NULL){
		if(strcmp(pid, p->pid)>=0 && strcmp(pid, p->nxt->pid)<0){
			return p;
		}
		p=p->nxt;
	}
	return p;
}

void add_batch(char *pid, char *name, int qty, int unit_cost){	
	Batch *b = malloc(sizeof(Batch));
	b->qty = qty, b->unit_cost = unit_cost, b->bid=store->next_batch_id++, b->nxt = NULL;
	Product *p = find_product(pid);
	if(p == NULL){
		p = malloc(sizeof(Product));
		p->pid = malloc(sizeof(char)*16);
		p->name = malloc(sizeof(char)*16);
		strcpy(p->pid, pid);
		strcpy(p->name, name);
		p->price = -1;
		p->stock = qty;
		p->value = qty * unit_cost;
		p->bhd = p->btl = b;
		p->nxt = store->phd;
		store->phd = p;	
	}else if(strcmp(p->pid, pid)==0){
		p->stock += qty;
		p->value += qty * unit_cost;
		if(p->bhd == NULL){
			p->bhd = p->btl = b;
		}else{
			p->btl->nxt = b;
			p->btl = b;
		}
	}else{
		Product *q = malloc(sizeof(Product));
		q->pid = pid;
		q->name = name;
		q->stock = qty;
		q->price = -1;
		q->value = qty * unit_cost;
		q->bhd = q->btl = b;
		q->nxt = p->nxt;
		p->nxt = q;			
	}	
}

bool update_price(char *pid, int price){
	Product *p = find_product(pid);
	if(p==NULL || strcmp(p->pid, pid)!=0) return false;
	p->price = price;
	return true;
}

void set_promo(char *A, int N, char *B, int P){
	strcpy(store->A, A);
	strcpy(store->B, B);
	store->N = N;
	store->P = P;
}

//TODO
void add_cart(char *cid){
	return;
}
//TODO
void add_item(char *cid, char *pid, int qty){
	return;
}
//TODO
bool print_receipt(char *cid){
	return false;
}

bool print_result(char *pid){
	Product *p = find_product(pid);
	if(p==NULL || strcmp(p->pid, pid)!=0) return false;

	if(p->price == -1) printf("QUERY %s %s price=none stock=%d\n", pid, p->name, p->stock);
	else printf("QUERY %s %s price=%d stock=%d\n", pid, p->name, p->price, p->stock); 
	Batch *b = p->bhd;
	while(b!=NULL){
		printf("  #%d qty=%d cost=%d\n", b->bid, b->qty, b->unit_cost);
		b=b->nxt;
	}
	return true;
}

void print_report(){
	printf("REPORT\n");
	Product *p = store->phd;
	while(p!=NULL){
		printf("  %s stock=%d value=%d\n", p->pid, p->stock, p->value);
		p=p->nxt;
	}
	printf("REVENUE %d\n", store->revenue);
	printf("COGS %d\n", store->cogs);
	printf("GIFTCOST %d\n", store->gift_cost);
	printf("PROFIT %d\n", store->revenue - store->cogs - store->gift_cost);	
}


void quit(){
	Product *p = store->phd;	
	while(p!=NULL){
		Product *q = p;
		free(q->pid), free(q->name);
		Batch *b = q->bhd;
		while(b!=NULL){
			Batch *c = b;
			b=b->nxt;
			c->nxt=NULL;
			free(c);
		}
		p=p->nxt;	
		q->nxt = NULL;
		free(q);
	}
	free(store->A), free(store->B);
	free(store);
}
