#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

int import(char *file);

int main(){
	init();
	char cmd[16];
	while(scanf("%s", cmd) == 1){
		if(strcmp(cmd, "IMPORT")==0){
			char file[130];
			scanf("%s", file);		
			printf("OK IMPORT %d\n", import(file));
		}else if(strcmp(cmd, "PRICE")==0){
			char pid[16];
			int price;
			scanf("%s %d", pid, &price);
			update_price(pid, price);
			printf("OK PRICE %s %d\n", pid, price);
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
			printf("OK ADD %s %s %d\n", cid, pid, add_item(cid, pid, qty));
		}else if(strcmp(cmd, "CHECKOUT")==0){
			char cid[16];
			scanf("%s", cid);
			print_receipt(cid);
		}else if(strcmp(cmd, "QUERY")==0){
			char pid[16];
			scanf("%s", pid);
			print_result(pid);
		}else if(strcmp(cmd, "REPORT")==0){
			print_report();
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
		add_batch(pid, name, qty, unit_cost);
	}
	fclose(fp);
	return batches;
}
