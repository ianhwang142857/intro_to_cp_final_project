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
	struct Product *nxt, *prv;
};

struct Batch{
	int qty, unit_cost, bid;
	struct Batch *nxt;
};

struct Cart{
	char *cid;
	Item *ihd;
	struct Cart *nxt, *prv;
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

static Cart* find_cart(char *cid){
	Cart *c = store->chd;
	while(c!=NULL){
		if(strcmp(cid, c->cid)==0) return c;
		c=c->nxt;
	}
	return NULL;
}

static Item* find_item(Cart *c, char *pid){
	Item *i = c->ihd;
	if(i==NULL) return NULL;
	if(strcmp(pid, i->pid)<0) return NULL;
	while(i!=NULL && i->nxt!=NULL){
		if(strcmp(pid, i->pid)>=0 && strcmp(pid, i->nxt->pid)<0){
			return i;
		}
		i=i->nxt;
	}
	return i;
}

static void insert_product(Product *p){	
	Product *q = find_product(p->pid);
	if(q==NULL){
		p->prv = NULL;
		p->nxt = store->phd;
		if(store->phd!=NULL) store->phd->prv = p;
		store->phd = p;
	}else{
		p->prv = q;
		p->nxt = q->nxt;
		if(q->nxt != NULL) q->nxt->prv = p;
		q->nxt = p;
	}	
}

static void insert_batch(Batch *b, Product *p){
	if(p->bhd==NULL){
		p->bhd=b;
		p->btl=b;	
	}else{
		p->btl->nxt=b;
	}	
}

static void remove_bhd(Product *p){
	Batch *b = p->bhd;
	if(b->nxt==NULL) p->btl = NULL;
	p->bhd = b->nxt;
	b->nxt = NULL;
	free(b);
	b=NULL;
}

static void remove_product(Product *p){
	while(p->bhd!=NULL){
		remove_bhd(p);
	}
	Product *n = p->prv;
	Product *q = p->nxt;
	if(n==NULL && q==NULL){
		store->phd=NULL;
	}else if(n==NULL){
		q->prv=NULL;
		p->nxt=NULL;
		store->phd=q;
	}else if(q==NULL){
		n->nxt=NULL;
		p->prv=NULL;	
	}else{
		n->nxt=q;
		q->prv=n;
		p->prv=NULL;
		p->nxt=NULL;	
	}
	free(p);
	p=NULL;
}

static void remove_cart(Cart *c){
	Item *i = c->ihd;
	while(i!=NULL){
		Item *j = i;
		free(j->pid);
		j->pid=NULL;
		i=i->nxt;
		j->nxt=NULL;
		free(j);	
	}
	Cart *b = c->prv;
	Cart *d = c->nxt;
	if(b==NULL && d==NULL){
		store->chd=NULL;
	}else if(b==NULL){
		d->prv=NULL;
		c->nxt=NULL;
		store->chd=d;
	}else if(d==NULL){
		b->nxt=NULL;
		c->prv=NULL;
	}else{
		b->nxt = d;
		d->prv = b;
		c->prv = NULL;
		c->nxt = NULL;
	}
	free(c);
	c=NULL;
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
		p->nxt = p->prv = NULL;
		insert_batch(b, p);
		insert_product(p);
	}else if(strcmp(p->pid, pid)==0){
		p->stock += qty;
		p->value += qty * unit_cost;
		insert_batch(b, p);
	}else{
		Product *q = malloc(sizeof(Product));
		q->pid = malloc(sizeof(char)*16);
		q->name = malloc(sizeof(char)*16);
		strcpy(q->pid, pid);
		strcpy(q->name, name);
		q->stock = qty;
		q->price = -1;
		q->value = qty * unit_cost;
		q->nxt = q->prv = NULL;
		insert_batch(b, q);
		insert_product(q);
	}	
}

bool update_price(char *pid, int price){
	Product *p = find_product(pid);
	if(p==NULL || strcmp(p->pid, pid)!=0) return false;
	p->price = price;
	return true;
}

void set_promo(char *A, int N, char *B, int P){
	if(store->A==NULL){
		store->A = malloc(sizeof(char)*16);
		store->B = malloc(sizeof(char)*16);
	}
	strcpy(store->A, A);
	strcpy(store->B, B);
	store->N = N;
	store->P = P;
}

void add_cart(char *cid){
	Cart *c = malloc(sizeof(Cart));
	c->cid = malloc(sizeof(char)*16);	
	strcpy(c->cid, cid);
	c->ihd = NULL;
	c->nxt = store->chd;
	c->prv = NULL;
	if(store->chd != NULL) store->chd->prv = c;
	store->chd = c;
}

int add_item(char *cid, char *pid, int qty){
	Cart *c = find_cart(cid);
	if(c==NULL) return -1;
	Item *i = find_item(c, pid);
	if(i == NULL){
		i = malloc(sizeof(Item));
		i->pid = malloc(sizeof(char)*16);
		strcpy(i->pid, pid);
		i->qty = qty;
		i->nxt = c->ihd;
		c->ihd = i;	
		return qty;
	}else if(strcmp(i->pid, pid)==0){
		i->qty += qty;
		return i->qty;
	}else{
		Item *j = malloc(sizeof(Item));
		j->pid = malloc(sizeof(char)*16);
		strcpy(j->pid, pid);
		j->qty = qty;
		j->nxt = i->nxt;
		i->nxt = j;
		return qty;
	}	
}

bool print_receipt(char *cid){
	Cart *c = find_cart(cid);
	if(c==NULL){
		printf("ERR NO_CART\n");
		return false;
	}
	// Check
	int NA = 0;
	Item *i = c->ihd;
	while(i!=NULL){
		Product *p = find_product(i->pid);
		if(p->price==-1){
			printf("ERR NO_PRICE\n");
			remove_cart(c);
			return false;
		}
		if(p->stock<i->qty){
			printf("ERR INSUFFICIENT %s\n", i->pid);
			remove_cart(c);
			return false;
		}
		if(store->A!=NULL && strcmp(i->pid, store->A)==0) NA=i->qty;
		i=i->nxt;
	}
	printf("RECEIPT %s\n", cid);
	// Price and Take stock
	int total=0, cost=0;
	i = c->ihd;
	while(i!=NULL){
		Product *p = find_product(i->pid);
		int P = 100, subtotal = 0;
		if(store->B!=NULL && NA>=store->N && strcmp(i->pid, store->B)==0){
			P=store->P;
			subtotal = (p->price * i->qty * P + 50) / 100;
			printf("  %s x%d @%d *%d%% = %d\n", 
				i->pid, i->qty, p->price, P, subtotal);
		}else{
			subtotal = (p->price * i->qty * P + 50) / 100;
			printf("  %s x%d @%d = %d\n", 
				i->pid, i->qty, p->price, subtotal);	
		}
		total += subtotal;
		while(i->qty){
			Batch *b = p->bhd;
			if(i->qty>=b->qty){
				cost += b->qty * b->unit_cost;
				i->qty -= b->qty;
				p->stock -= b->qty;
				p->value -= b->qty * b->unit_cost;
				b=NULL;
				remove_bhd(p);
			}else{
				cost += i->qty * b->unit_cost;
				b->qty -= i->qty;
				p->stock -= i->qty;
				p->value -= i->qty * b->unit_cost;
				i->qty = 0;
			}	
		}
		/*
		if(p->stock==0) {
			remove_product(p);
		}
		*/
		i=i->nxt;
	}

	printf("TOTAL %d\n", total);
	printf("COST %d\n", cost);
	
	// Gifts
	int gift_cost = 0, gn=0;
	for(int i=1; i<=total/1000; ++i){
		Product *p=store->phd;
		Product *gp=NULL;
		int diff=0;
		while(p!=NULL){
			if(p->price!=-1 && p->stock>0){
				Batch *b=p->bhd;
				if(b!=NULL && (gp==NULL || p->price - b->unit_cost<diff)){
					gp=p;
					diff=p->price - b->unit_cost;
				}	
			}	
			p=p->nxt;
		}
		if(gp==NULL) break;
		Batch *gb=gp->bhd;
		printf("GIFT %s @%d\n", gp->pid, gb->unit_cost);
		gift_cost += gb->unit_cost;
		gn++;
		gp->stock--;
		gp->value -= gb->unit_cost;
		gb->qty--;
		if(gb->qty==0){
			remove_bhd(gp);
		}	
		//if(gp->stock==0) remove_product(gp);	
	}
	if(gn==0) printf("GIFT none\n");
	if(gn<total/1000) printf("GIFT_SHORT %d\n", total/1000-gn);	

	// Totals
	int profit = total - cost - gift_cost;
	store->revenue += total;
	store->cogs += cost;
	store->gift_cost += gift_cost;
	printf("PROFIT %d\n", profit);

	remove_cart(c);
	return true;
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
		if(p->stock>0){
			printf("  %s stock=%d value=%d\n", p->pid, p->stock, p->value);
		}
		p=p->nxt;
	}
	printf("REVENUE %d\n", store->revenue);
	printf("COGS %d\n", store->cogs);
	printf("GIFTCOST %d\n", store->gift_cost);
	printf("PROFIT %d\n", store->revenue - store->cogs - store->gift_cost);	
}

void quit(){
	while(store->phd!=NULL){
		remove_product(store->phd);
	}		
	Cart *c = store->chd;
	if(store->chd!=NULL) store->chd=NULL;
	while(c!=NULL){
		Cart *d = c;
		c=c->nxt;
		if(d->nxt!=NULL) d->nxt=NULL;
		if(c!=NULL) c->prv=NULL;
		free(d->cid);
		d->cid=NULL;
		Item *i = d->ihd;
		if(d->ihd!=NULL) d->ihd = NULL;
		while(i!=NULL){
			Item *j = i;
			i=i->nxt;
			if(j->nxt!=NULL) j->nxt=NULL;
			free(j->pid);
			j->pid=NULL;
			free(j);
		}
		free(d);
	}
	if(store->A!=NULL){
		free(store->A), free(store->B);
		store->A=NULL;
		store->B=NULL;
	}
	free(store);
}
