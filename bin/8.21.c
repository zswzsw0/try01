#define _CRT_SECURE_NO_WARNINGS
#define M 100
#include<stdio.h>
int main() {
	int flag = 0;
	int a[M+1] = {[97] = 1 ,[98] = 3 ,[99] = 5,[100] = 7 }, b[M+1] = {[98] = 1 ,[99] = 2,[100] = 6 }, c[M+1] = {0}, n = 0;





	for (int i = M; i >= 1; i--)
	{
		int m = a[i] + b[i] + n;
		c[i] = m % 10 ;
		if (m >= 10) n = 1;
		else n = 0;
		
		
	}
	for (int i = 1; i <= M; i++)
	{
		if (a[i] != 0) flag = 1;
		if (flag == 1)printf("%d", c[i]);
	}
	return 0;
}