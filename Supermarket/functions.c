#include "Super.h"
#include "stdio.h"
#include "stdlib.h"
#define NUM 5  

struct item goods[NUM];
int turn_on = 1;


void menu()
{
	printf("*******************************************\n");
	printf("\t欢迎使用超市管理系统！\n");
	printf("*******************************************\n");

	printf("请选择数字进行操作：\n");
	printf("*******************************************\n");
	printf("1. 建立库存信息\n");
	printf("2. 显示库存信息\n");
	printf("3. 购物车\n");
	printf("4. 结算\n");
	printf("5. 退出系统\n");
	printf("*******************************************\n");
	printf("请选择数字1到5\n");

}

void shop_car()
{
	int choice;
	while (turn_on)
	{
		shop_car_menu();
		printf("\n");
		scanf_s("%d", &choice);
		if (choice < 1 || choice > 4)
		{
			printf("输入错误，请重新输入：\n");
			scanf_s("%d", &choice);
		}
		else
		{
			switch (choice)
			{
			case 1:show_goods(); break;
			case 2:add_goods(); break;
			case 3:delete_goods(); break;
			case 4:out_car(); break;
			
			}
		}
	}
}

void shop_car_menu() 
{
	printf("请选择数字进行操作：\n");
	printf("_____________我的购物车_____________\n");
	printf("1. 显示购物车清单\n");
	printf("2. 添加商品\n");
	printf("3.删除购物车中的商品\n");
	printf("4. 退出购物车\n");
	printf("_____________________________________\n");
	printf("请选择数字1到4\n");
}

void add_goods()
{
	Connect();

	SQLCHAR sql[] =
		"INSERT INTO Supermarket.dbo.shop_car_list (S_id, S_name, S_price, S_quantity) "
		"VALUES (?, ?, ?, ?)";
	ret = SQLPrepare(hstmt, sql, SQL_NTS);
	if (!SQL_SUCCEEDED(ret)) {
		printf("SQLPrepare 失败\n");
		SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
		return;
	}

	int n,quantity;
	char G_name, G_id;
	float out_price;
	printf("请输入本次要添加的商品数量(1~%d)：", NUM);
	scanf_s("%d", &n);
	if (n <= 0 || n > NUM) {
		printf("数量非法!\n");
		SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
		return;
	}

	for (int i = 0; i < n; ++i) {
		printf("\n====== 第 %d 条商品 ======\n", i + 1);
		printf("商品编号：");
		scanf_s("%19s", goods[i].id, (unsigned)sizeof(goods[i].id));

		printf("商品名称：");
		scanf_s("%49s", goods[i].name, (unsigned)sizeof(goods[i].name));

		printf("商品价格：");
		scanf_s("%f", &goods[i].out_price);

		printf("商品数量：");
		scanf_s("%d", &goods[i].quantity);


		/* 绑定 4 个参数 */
		SQLLEN lenId = SQL_NTS;
		SQLLEN lenName = SQL_NTS;
		SQLLEN lenOut = 0;
		SQLLEN lenQty = 0;


		SQLBindParameter(hstmt, 1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR,
			sizeof(goods[i].id), 0, goods[i].id, 0, &lenId);
		SQLBindParameter(hstmt, 2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR,
			sizeof(goods[i].name), 0, goods[i].name, 0, &lenName);
		SQLBindParameter(hstmt, 3, SQL_PARAM_INPUT, SQL_C_FLOAT, SQL_FLOAT,
			0, 0, &goods[i].out_price, 0, &lenOut);
		SQLBindParameter(hstmt, 4, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER,
			0, 0, &goods[i].quantity, 0, &lenQty);

		ret = SQLExecute(hstmt);
		if (!SQL_SUCCEEDED(ret)) {
			/* 打印错误信息 */
			SQLCHAR  state[7];
			SQLINTEGER nativeErr;
			SQLCHAR  msg[256];
			SQLSMALLINT len;
			SQLGetDiagRec(SQL_HANDLE_STMT, hstmt, 1,
				state, &nativeErr, msg, sizeof(msg), &len);
			printf("插入失败：[%s] %s\n", state, msg);
		}
		else {
			printf("=> 第 %d 条插入成功\n", i + 1);
		}

		SQLFreeStmt(hstmt, SQL_RESET_PARAMS);
		SQLFreeStmt(hstmt, SQL_CLOSE);
	}
	Free();
}

void delete_goods()
{
	Connect();

	printf("请输入要删除的商品编号：");
	scanf_s("%s", goods[0].id, (unsigned)sizeof(goods[0].id));
	SQLCHAR sql[] = "DELETE FROM Supermarket.dbo.shop_car_list WHERE S_id = ?";
	ret = SQLPrepare(hstmt, sql, SQL_NTS);
	if (!SQL_SUCCEEDED(ret)) {
		printf("SQLPrepare 失败\n");
		SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
		return;
	}
	SQLLEN lenId = SQL_NTS;
	SQLBindParameter(hstmt, 1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR,
		sizeof(goods[0].id), 0, goods[0].id, 0, &lenId);
	ret = SQLExecute(hstmt);
	if (!SQL_SUCCEEDED(ret)) {
		/* 打印错误信息 */
		SQLCHAR  state[7];
		SQLINTEGER nativeErr;
		SQLCHAR  msg[256];
		SQLSMALLINT len;
		SQLGetDiagRec(SQL_HANDLE_STMT, hstmt, 1,
			state, &nativeErr, msg, sizeof(msg), &len);
		printf("删除失败：[%s] %s\n", state, msg);
	}
	else {
		printf("删除成功\n");
	}

}

void show_goods()
{
	Connect();

	/* 2. 执行查询 */
	SQLCHAR sql[] = "SELECT S_name, S_id, S_price, S_quantity "
		"FROM Supermarket.dbo.shop_car_list";
	ret = SQLExecDirect(hstmt, sql, SQL_NTS);
	if (!SQL_SUCCEEDED(ret))
	{
		printf("查询库存失败！\n");
		SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
		return;
	}

	/* 3. 绑定列缓冲区 */
	char  name[10] = { 0 };
	char  id[10] = { 0 };
	float out_price = 0.0f;
	int   quantity = 0;

	SQLLEN indName = 0, indId = 0, indPrice = 0, indQty = 0;

	SQLBindCol(hstmt, 1, SQL_C_CHAR, name, sizeof(name), &indName);
	SQLBindCol(hstmt, 2, SQL_C_CHAR, id, sizeof(id), &indId);
	SQLBindCol(hstmt, 3, SQL_C_FLOAT, &out_price, 0, &indPrice);
	SQLBindCol(hstmt, 4, SQL_C_LONG, &quantity, 0, &indQty);

	/* 4. 打印表头 */
	printf("商品名称\t编号\t\t售价\t\t数量\n");
	printf("-----------------------------------------------------------\n");

	/* 5. 逐行取数据并打印 */
	while ((ret = SQLFetch(hstmt)) != SQL_NO_DATA)
	{
		if (SQL_SUCCEEDED(ret))
		{
			printf("%s\t%s\t%.2f\t\t%d\n",
				name, id, out_price, quantity);
			printf("-----------------------------------------------------------\n");

		}
	}


	/* 6. 释放句柄 */
	Free();
}

void out_car()
{
	printf("正在退出......\n");
	printf("\n");
	turn_on = 0;
}

void establish()
{
	Connect();

	SQLCHAR sql[] =
		"INSERT INTO Supermarket.dbo.Goods (G_id, G_name, in_price, out_price, quantity) "
		"VALUES (?, ?, ?, ?, ?)";
	ret = SQLPrepare(hstmt, sql, SQL_NTS);
	if (!SQL_SUCCEEDED(ret)) {
		printf("SQLPrepare 失败\n");
		SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
		return;
	}

	int n;
	printf("请输入本次要添加的商品数量(1~%d)：", NUM);
	scanf_s("%d", &n);
	if (n <= 0 || n > NUM) {
		printf("数量非法!\n");
		SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
		return;
	}

	for (int i = 0; i < n; ++i) {
		printf("\n====== 第 %d 条商品 ======\n", i + 1);
		printf("商品编号：");
		scanf_s("%19s", goods[i].id, (unsigned)sizeof(goods[i].id));

		printf("商品名称：");
		scanf_s("%49s", goods[i].name, (unsigned)sizeof(goods[i].name));

		printf("商品进价：");
		scanf_s("%f", &goods[i].in_price);

		printf("商品售价：");
		scanf_s("%f", &goods[i].out_price);

		printf("商品数量：");
		scanf_s("%d", &goods[i].quantity);

		/* 绑定 5 个参数 */
		SQLLEN lenId = SQL_NTS;
		SQLLEN lenName = SQL_NTS;
		SQLLEN lenIn = 0;
		SQLLEN lenOut = 0;
		SQLLEN lenQty = 0;

		SQLBindParameter(hstmt, 1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR,
			sizeof(goods[i].id), 0, goods[i].id, 0, &lenId);
		SQLBindParameter(hstmt, 2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR,
			sizeof(goods[i].name), 0, goods[i].name, 0, &lenName);
		SQLBindParameter(hstmt, 3, SQL_PARAM_INPUT, SQL_C_FLOAT, SQL_FLOAT,
			0, 0, &goods[i].in_price, 0, &lenIn);
		SQLBindParameter(hstmt, 4, SQL_PARAM_INPUT, SQL_C_FLOAT, SQL_FLOAT,
			0, 0, &goods[i].out_price, 0, &lenOut);
		SQLBindParameter(hstmt, 5, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER,
			0, 0, &goods[i].quantity, 0, &lenQty);

		ret = SQLExecute(hstmt);
		if (!SQL_SUCCEEDED(ret)) {
			/* 打印错误信息 */
			SQLCHAR  state[7];
			SQLINTEGER nativeErr;
			SQLCHAR  msg[256];
			SQLSMALLINT len;
			SQLGetDiagRec(SQL_HANDLE_STMT, hstmt, 1,
				state, &nativeErr, msg, sizeof(msg), &len);
			printf("插入失败：[%s] %s\n", state, msg);
		}
		else {
			printf("=> 第 %d 条插入成功\n", i + 1);
		}

		SQLFreeStmt(hstmt, SQL_RESET_PARAMS);
		SQLFreeStmt(hstmt, SQL_CLOSE);
	}
	Free();
}


void print_goods()
{
	Connect();
	
	/* 2. 执行查询 */
	SQLCHAR sql[] = "SELECT G_name, G_id, out_price, quantity "
		"FROM Supermarket.dbo.Goods";
	ret = SQLExecDirect(hstmt, sql, SQL_NTS);
	if (!SQL_SUCCEEDED(ret))
	{
		printf("查询库存失败！\n");
		SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
		return;
	}

	/* 3. 绑定列缓冲区 */
	char  name[10] = { 0 };
	char  id[10] = { 0 };
	float out_price = 0.0f;
	int   quantity = 0;

	SQLLEN indName = 0, indId = 0, indPrice = 0, indQty = 0;

	SQLBindCol(hstmt, 1, SQL_C_CHAR, name, sizeof(name), &indName);
	SQLBindCol(hstmt, 2, SQL_C_CHAR, id, sizeof(id), &indId);
	SQLBindCol(hstmt, 3, SQL_C_FLOAT, &out_price, 0, &indPrice);
	SQLBindCol(hstmt, 4, SQL_C_LONG, &quantity, 0, &indQty);

	/* 4. 打印表头 */
	printf("商品名称\t编号\t\t售价\t\t库存\n");
	printf("-----------------------------------------------------------\n");

	/* 5. 逐行取数据并打印 */
	while ((ret = SQLFetch(hstmt)) != SQL_NO_DATA)
	{
		if (SQL_SUCCEEDED(ret))
		{
			printf("%s\t%s\t%.2f\t\t%d\n",
				name, id, out_price, quantity);
			printf("-----------------------------------------------------------\n");
		
		}
	}

	
	/* 6. 释放句柄 */
	Free();
}

void pay_goods()
{
	Connect();
	SQLCHAR sql[] = "SELECT S_price, S_quantity FROM Supermarket.dbo.shop_car_list";
	ret = SQLExecDirect(hstmt, sql, SQL_NTS);

	if (!SQL_SUCCEEDED(ret)) {
		SQLCHAR sqlState[6], messageText[SQL_MAX_MESSAGE_LENGTH];
		SQLINTEGER nativeError;
		SQLSMALLINT textLength;
		SQLGetDiagRec(SQL_HANDLE_STMT, hstmt, 1, sqlState, &nativeError, messageText, sizeof(messageText), &textLength);
		printf("查询失败！错误信息: %s\n", messageText);
		SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
		return;
	}

	// 绑定结果列
	float price = 0.0f;
	int quantity = 0;
	SQLBindCol(hstmt, 1, SQL_C_FLOAT, &price, 0, NULL);
	SQLBindCol(hstmt, 2, SQL_C_SLONG, &quantity, 0, NULL);

	// 计算总价
	float total_price = 0.0f;
	while (SQLFetch(hstmt) == SQL_SUCCESS) {
		total_price += price * quantity;
	}
	printf("正在结算......\n");
	printf("您的购物车货物总价为：%.2f元\n", total_price);
	printf("\n");
}

void out_of_system()
{
	printf("正在退出...\n");
	exit(0);
}

