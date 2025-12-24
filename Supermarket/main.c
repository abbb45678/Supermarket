#include "stdio.h"  
#include "stdlib.h"  
#include "Super.h"  
#include "string.h"
#include "windows.h"
#include "sql.h"
#include "sqlext.h"
#include "sqltypes.h"	
#include "malloc.h"

SQLRETURN ret;
SQLHENV  henv = SQL_NULL_HENV;
SQLHDBC  hdbc = SQL_NULL_HDBC;
SQLHSTMT hstmt = SQL_NULL_HSTMT;

void Connect()
{
	henv = SQL_NULL_HENV;
	hdbc = SQL_NULL_HDBC;
	hstmt = SQL_NULL_HSTMT;

	ret = SQLAllocHandle(SQL_HANDLE_ENV,SQL_NULL_HANDLE,&henv);
	if(!SQL_SUCCEEDED(ret))
	{
		printf("分配环境句柄失败\n");
		return;
	}

	ret = SQLSetEnvAttr(henv, SQL_ATTR_ODBC_VERSION, (void*)SQL_OV_ODBC3, SQL_IS_INTEGER);
	if (!SQL_SUCCEEDED(ret)) {
		printf("SQLSetEnvAttr 失败，错误码: %d\n", ret);
		SQLFreeHandle(SQL_HANDLE_ENV, henv); // 释放环境句柄
		henv = SQL_NULL_HENV;
		return;
	}

	ret = SQLAllocHandle(SQL_HANDLE_DBC, henv, &hdbc);
	if (!SQL_SUCCEEDED(ret)) {
		printf("SQLAllocHandle(DBC) 失败，错误码: %d\n", ret);
		SQLFreeHandle(SQL_HANDLE_ENV, henv); // 释放环境句柄
		henv = SQL_NULL_HENV;
		return;
	}

	// 连接数据库
	ret = SQLConnect(hdbc,
		(unsigned char*)"Supermarket", SQL_NTS,
		(unsigned char*)"sa", SQL_NTS,
		(unsigned char*)"", SQL_NTS);
	if (!(ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO)) {
		printf("SQLConnect 失败，错误码: %d\n", ret);
		// 释放已分配的连接和环境句柄
		SQLFreeHandle(SQL_HANDLE_DBC, hdbc);
		hdbc = SQL_NULL_HDBC;
		SQLFreeHandle(SQL_HANDLE_ENV, henv);
		henv = SQL_NULL_HENV;
		return;
	}

	//  分配语句句柄
	ret = SQLAllocHandle(SQL_HANDLE_STMT, hdbc, &hstmt);
	if (!SQL_SUCCEEDED(ret)) {
		printf("SQLAllocHandle(STMT) 失败，错误码: %d\n", ret);
		// 断开连接并释放句柄
		SQLDisconnect(hdbc);
		SQLFreeHandle(SQL_HANDLE_DBC, hdbc);
		hdbc = SQL_NULL_HDBC;
		SQLFreeHandle(SQL_HANDLE_ENV, henv);
		henv = SQL_NULL_HENV;
		return;
	}
}

void Free() {
	// 释放语句句柄
	if (hstmt != SQL_NULL_HSTMT) {
		SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
		hstmt = SQL_NULL_HSTMT;
	}

	// 断开连接并释放连接句柄
	if (hdbc != SQL_NULL_HDBC) {
		SQLDisconnect(hdbc);
		SQLFreeHandle(SQL_HANDLE_DBC, hdbc);
		hdbc = SQL_NULL_HDBC;
	}

	//  释放环境句柄（若有效）
	if (henv != SQL_NULL_HENV) {
		SQLFreeHandle(SQL_HANDLE_ENV, henv);
		henv = SQL_NULL_HENV;
	}
}


int main()  
{  
	int choice;

	while (1)
	{
		menu();
		printf("\n");
		scanf_s("%d", &choice);
		if (choice < 1 || choice > 5)
		{
			printf("输入错误，请重新输入：\n");
			scanf_s("%d", &choice);
		}
		else
		{
			switch (choice)
			{
				case 1:
					establish(); 
					printf("\n");
				break;
				case 2:
					print_goods();
					printf("\n");
				break;
				case 3:
					shop_car(); 
					printf("\n");
				break;
				case 4:pay_goods(); break;
				case 5:out_of_system(); break;
			}
		}
	}
	return 0;  
}