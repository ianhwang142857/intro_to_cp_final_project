#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "store.h"

struct Store{
	int next_batch_id, revenue, cogs, gift_cost
		, product_count, promo_count, batch_count;
	struct Product *phd;
	struct Cart *chd;
	char *A, *B;
	int N, P;
};

struct Product{
	int price, stock, value;
	char *pid, *name;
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
	struct Cart *nxt, *prv;
};

struct Item{
	int qty;
	char *pid;
	struct Item *nxt; 
};

Store *store = NULL;

void init(int next_batch_id){
	store = malloc(sizeof(Store));
	store->next_batch_id = next_batch_id;
	store->revenue = store->cogs = store->gift_cost = 0; 
	store->product_count = store->promo_count = store->batch_count = 0;
	store->phd = NULL; 
	store->chd = NULL;
	store->A = store->B = NULL;
	store->N = 0, store->P = 100;
}

static Product* create_product(char *pid, char *name, int price){
	Product *p = malloc(sizeof(Product));
	p->price = price;
	p->stock = 0;
	p->value = 0;
	p->pid = malloc(sizeof(char)*16);
	p->name = malloc(sizeof(char)*32);
	strcpy(p->pid, pid);
	strcpy(p->name, name);
	p->bhd = p->btl = NULL;
	p->nxt = NULL;
	return p;
}

static Batch* create_batch(int qty, int unit_cost, int bid){
	Batch *b = malloc(sizeof(Batch));
	b->qty = qty;
	b->unit_cost = unit_cost;
	b->bid = bid;
	b->nxt = NULL;
	return b;
}

static Cart* create_cart(char *cid){
	Cart *c = malloc(sizeof(Cart));
	c->cid = malloc(sizeof(char)*16);	
	strcpy(c->cid, cid);
	c->ihd = NULL;
	c->nxt = c->prv = NULL;
	return c;
}

static Item* create_item(char *pid, int qty){
	Item *i = malloc(sizeof(Item));
	i->pid = malloc(sizeof(char)*16);
	strcpy(i->pid, pid);
	i->qty = qty;
	i->nxt = NULL;
	return i;
}

static Product* find_product(char *pid){
	Product *p = store->phd;
	while(p!=NULL){
		if(strcmp(pid, p->pid)==0) return p;
		p=p->nxt;
	}
	return NULL;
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
	while(i!=NULL){
		if(strcmp(pid, i->pid)==0) return i;
		i=i->nxt;
	}
	return NULL;
}

static void insert_product(Product *p){	
	store->product_count++;
	Product *q = store->phd;
	if(q==NULL || strcmp(p->pid, q->pid)<0){
		p->nxt = store->phd;
		store->phd = p;	
		return;
	}
	while(q!=NULL){
		if(strcmp(q->pid, p->pid)<0 && (q->nxt==NULL || strcmp(p->pid, q->nxt->pid)<0)){
			p->nxt = q->nxt;
			q->nxt = p;	
			return;	
		}
		q=q->nxt;
	}
}

static void insert_batch(Batch *b, Product *p){
	store->batch_count++;
	p->stock += b->qty;
	p->value += b->qty * b->unit_cost;
	if(p->bhd==NULL){
		p->bhd=b;
		p->btl=b;	
	}else{
		p->btl->nxt=b;
		p->btl = b;
	}	
}

static void insert_cart(Cart *c){
	c->nxt = store->chd;
	if(store->chd != NULL) store->chd->prv = c;
	store->chd = c;
}

static void insert_item(Item *i, Cart *c){
	Item *j = c->ihd;
	if(j==NULL || strcmp(i->pid, j->pid)<0){
		i->nxt = c->ihd;		
		c->ihd = i;
		return;
	}
	while(j!=NULL){
		if(strcmp(j->pid, i->pid)<0 && (j->nxt==NULL || strcmp(i->pid, j->nxt->pid)<0)){
			i->nxt = j->nxt;
			j->nxt = i;
			return;
		}
		j=j->nxt;
	}
}

static void remove_batch(Product *p){
	store->batch_count--;
	Batch *b = p->bhd;
	p->stock -= b->qty;
	p->value -= b->qty * b->unit_cost;
	if(b->nxt==NULL) p->btl = NULL;
	p->bhd = b->nxt;
	b->nxt = NULL;
	free(b);
	b=NULL;
}

static void remove_product(){
	store->product_count--;
	Product *p = store->phd;
		
	while(p->bhd!=NULL){
		remove_batch(p);
	}
	free(p->pid);
	free(p->name);
	p->pid = NULL;
	p->name = NULL;
	store->phd = p->nxt;
	p->nxt = NULL;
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
	free(c->cid);
	free(c);
	c=NULL;
}

void add_product(char *pid, char *name, int price){
	Product *p = create_product(pid, name, price);
	insert_product(p);	
}

void add_batch(char *pid, char *name, int qty, int unit_cost, int bid){	
	if(bid==-1) bid=store->next_batch_id++;
	Batch *b = create_batch(qty, unit_cost, bid);
	Product *p = find_product(pid);
	if(p == NULL){
		p = create_product(pid, name, -1);
		insert_batch(b, p);
		insert_product(p);
	}else{
		insert_batch(b, p);
	}
}

bool update_price(char *pid, int price){
	Product *p = find_product(pid);
	if(p==NULL) return false;
	p->price = price;
	return true;
}

void set_promo(char *A, int N, char *B, int P){
	if(A==NULL) {
		store->promo_count = 0;
		return;
	}
	store->promo_count = 1;
	if(store->A==NULL){
		store->A = malloc(sizeof(char)*16);
		store->B = malloc(sizeof(char)*16);
	}
	strcpy(store->A, A);
	strcpy(store->B, B);
	store->N = N;
	store->P = P;
}

void set_totals(int revenue, int cogs, int gift_cost){
	store->revenue = revenue;
	store->cogs = cogs;
	store->gift_cost = gift_cost;
}

void add_cart(char *cid){
	Cart *c = create_cart(cid);
	insert_cart(c);
}

int add_item(char *cid, char *pid, int qty){
	Cart *c = find_cart(cid);
	if(c==NULL) return -2;
	Product *p = find_product(pid);
	if(p==NULL) return -1;
	Item *i = find_item(c, pid);
	if(i==NULL){
		i = create_item(pid, qty);
		insert_item(i, c);
		return qty;
	}else{
		i->qty += qty;
		return i->qty;
	}
}

char *print_receipt(char *cid){
	char *rt=malloc(sizeof(char)*50);
	Cart *c = find_cart(cid);
	if(c==NULL){
		strcpy(rt, "#NO_CART");
		return rt;
	}
	// Check
	int NA = 0;
	Item *i = c->ihd;
	while(i!=NULL){
		Product *p = find_product(i->pid);
		if(p->price==-1){
			strcpy(rt, "#NO_PRICE");
			remove_cart(c);
			return rt;
		}
		if(p->stock<i->qty){
			strcpy(rt, i->pid);
			remove_cart(c);
			return rt;
		}
		if(store->promo_count && store->A!=NULL && strcmp(i->pid, store->A)==0) NA=i->qty;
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
				b=NULL;
				remove_batch(p);
			}else{
				cost += i->qty * b->unit_cost;
				b->qty -= i->qty;
				p->stock -= i->qty;
				p->value -= i->qty * b->unit_cost;
				i->qty = 0;
			}	
		}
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
			remove_batch(gp);
		}	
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
	strcpy(rt, "#OK");
	return rt;
}

bool print_result(char *pid){
	Product *p = find_product(pid);
	if(p==NULL) return false;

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

bool save(char *file){
	FILE *fp = fopen(file, "w");
	if(fp==NULL) return false;
	fprintf(fp, "NEXT_BATCH %d\n", store->next_batch_id);
	fprintf(fp, "PRODUCTS %d\n", store->product_count);
	Product *p = store->phd;
	while(p!=NULL){
		fprintf(fp, "%s %d\n", p->pid, p->price);
		fprintf(fp, "%s\n", p->name);
		p=p->nxt;
	}
	fprintf(fp, "PROMO %d\n", store->promo_count);
	if(store->promo_count==1) fprintf(fp, "%s %d %s %d\n", store->A, store->N, store->B, store->P);
	fprintf(fp, "TOTALS %d %d %d\n", store->revenue, store->cogs, store->gift_cost);
	fprintf(fp, "BATCHES %d\n", store->batch_count);
	p = store->phd;
	while(p!=NULL){
		Batch *b = p->bhd;
		while(b!=NULL){
			fprintf(fp, "%s %d %d %d\n", p->pid, b->bid, b->qty, b->unit_cost);
			b=b->nxt;
		}
		p=p->nxt;
	}	
	fclose(fp);
	return true;
}

void quit(){
	while(store->phd!=NULL){
		remove_product();
	}		
	while(store->chd!=NULL){
		remove_cart(store->chd);
	}
	if(store->A!=NULL){
		free(store->A), free(store->B);
		store->A=NULL;
		store->B=NULL;
	}
	free(store);
	store=NULL;
}
