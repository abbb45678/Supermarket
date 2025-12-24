#pragma once
#include "stdio.h"  
#include "stdlib.h"  
#include "Super.h"  
#include "string.h"
#include "windows.h"
#include "sql.h"
#include "sqlext.h"
#include "sqltypes.h"	
#include "malloc.h"

extern SQLRETURN ret;
extern SQLHENV  henv;
extern SQLHDBC  hdbc;
extern SQLHSTMT hstmt;

struct item {
	char name[20];
	char id[10];
	float in_price;
	float out_price;
	int quantity;
};



void Connect();
void Free();
void shop_car();
void add_goods();
void delete_goods();
void show_goods();
void out_car();
void menu();
void shop_car_menu();
void establish(); 
void print_goods();
void out_of_system();
void pay_goods();
