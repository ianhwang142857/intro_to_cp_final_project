#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

int import(char *file);
bool load(char *file);

int main(){
	init(1);
	char cmd[16];
	while(scanf("%s", cmd) == 1){
		if(strcmp(cmd, "IMPORT")==0){
			char file[130];
			scanf("%s", file);
			int rt = import(file);	
			if(rt==-1) printf("ERR FILE_OPEN\n");
			else printf("OK IMPORT %d\n", rt);
		}else if(strcmp(cmd, "PRICE")==0){
			char pid[16];
			int price;
			scanf("%s %d", pid, &price);
			bool b = update_price(pid, price);
			if(b) printf("OK PRICE %s %d\n", pid, price);
			else printf("ERR NO_PRODUCT\n");
		}else if(strcmp(cmd, "PROMO")==0){
			char A[16], B[16];
			int N, P;
			scanf("%s %d %s %d", A, &N, B, &P);
			set_promo(A, N, B, P);
			printf("OK PROMO\n");
		}else if(strcmp(cmd, "CART")==0){
			char cid[16];
			scanf("%s", cid);
			add_cart(cid);
			printf("OK CART %s\n", cid);
		}else if(strcmp(cmd, "ADD")==0){
			char cid[16], pid[16];
			int qty;
			scanf("%s %s %d", cid, pid, &qty);
			qty = add_item(cid, pid, qty);
			if(qty == -2) printf("ERR NO_CART\n");
			else if(qty == -1) printf("ERR NO_PRODUCT\n");
			else printf("OK ADD %s %s %d\n", cid, pid, qty);
		}else if(strcmp(cmd, "CHECKOUT")==0){
			char cid[16];
			scanf("%s", cid);
			char *rt = print_receipt(cid);
			if(strcmp(rt, "#NO_CART")==0) printf("ERR NO_CART\n");
			else if(strcmp(rt, "#NO_PRICE")==0) printf("ERR NO_PRICE\n");
			else if(strcmp(rt, "#OK")!=0) printf("ERR INSUFFICIENT %s\n", rt);
			free(rt);
		}else if(strcmp(cmd, "QUERY")==0){
			char pid[16];
			scanf("%s", pid);
			if(!print_result(pid)) printf("ERR NO_PRODUCT\n");
		}else if(strcmp(cmd, "REPORT")==0){
			print_report();
		}else if(strcmp(cmd, "SAVE")==0){
			char file[130];
			scanf("%s", file);		
			if (!save(file)) printf("ERR FILE_OPEN\n");	
			else printf("OK SAVE\n");
		}else if(strcmp(cmd, "LOAD")==0){
			char file[130];
			scanf("%s", file);
			if (!load(file)) printf("ERR FILE_OPEN\n");
			else printf("OK LOAD\n");
		}else if(strcmp(cmd, "QUIT")==0){
			quit();
			printf("BYE\n");
			return 0;
		}
	}
}


int import(char *file){
	int batches = 0;
	FILE *fp = fopen(file, "r");
	if(fp==NULL) return -1;
	char line[130];
	while(fgets(line, sizeof(line), fp) != NULL){
		++batches;
		line[strcspn(line, "\r\n")] = '\0';
		char pid[130], name[130];
		int qty, unit_cost;

		int pos1 = strstr(line, "###\0")-line, 
		    pos2 = strstr(line, "@@@\0")-line, 
		    pos3 = strstr(line, "&&&\0")-line;
		strncpy(pid, line, pos1);
		pid[pos1] = '\0';
		strncpy(name, line+pos1+3, pos2-(pos1+3));
		name[pos2-(pos1+3)] = '\0';
		char tmp[130];
		strncpy(tmp, line+pos2+3, pos3-(pos2+3));
		tmp[pos3-(pos2+3)] = '\0';
		qty = atoi(tmp);
		unit_cost = atoi(line+pos3+3);	
		add_batch(pid, name, qty, unit_cost, -1);
	}
	fclose(fp);
	return batches;
}

bool load(char *file){
	FILE *fp = fopen(file, "r");
	if(fp==NULL) return false;
	quit();

	int next_batch_id, product_count, promo_count, batch_count;
	int revenue, cogs, gift_cost;

	fscanf(fp, "NEXT_BATCH %d\n", &next_batch_id);
	init(next_batch_id);	

	fscanf(fp, "PRODUCTS %d\n", &product_count);
	while(product_count--){
		char pid[130], name[130];
		int price;
		fscanf(fp, "%s %d", pid, &price);
		int ch;
		while((ch=fgetc(fp))!='\n'&&ch!=EOF);
		fgets(name, sizeof(name), fp);
		name[strcspn(name, "\r\n")] = '\0';
		add_product(pid, name, price);
	}
	
	fscanf(fp, "PROMO %d\n", &promo_count);
	while(promo_count--){
		char A[130], B[130];
		int N, P;
		fscanf(fp, "%s %d %s %d", A, &N, B, &P);
		set_promo(A, N, B, P);
	}

	fscanf(fp, "TOTALS %d %d %d\n", &revenue, &cogs, &gift_cost);
	set_totals(revenue, cogs, gift_cost);

	char line[130];
	fgets(line, sizeof(line), fp);
	line[strcspn(line, "\r\n")] = '\0';
	int pos = strstr(line, " \0")-line;
	batch_count = atoi(line+pos);
	while(batch_count--){
		char pid[130];
		int bid, qty, unit_cost;
		fgets(line, sizeof(line), fp);
		line[strcspn(line, "\r\n")] = '\0';
		int pos1 = strstr(line, " \0")-line; 
		int pos2 = strstr(line+pos1+1, " \0")-line;
		int pos3 = strstr(line+pos2+1, " \0")-line;
		strncpy(pid, line, pos1);
		pid[pos1] = '\0';
		char tmp[130];
		strncpy(tmp, line+pos1+1, pos2-(pos1+1));
		tmp[pos2-(pos1+1)] = '\0';
		bid = atoi(tmp);
		strncpy(tmp, line+pos2+1, pos3-(pos2+1));
		tmp[pos3-(pos2+1)] = '\0';
		qty = atoi(tmp);
		unit_cost = atoi(line+pos3+1);
		add_batch(pid, NULL, qty, unit_cost, bid);
	}	
	fclose(fp);
	return true;
}

