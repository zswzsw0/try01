#include<stdio.h>
int main() {
	int h, m,hs=0,ms=0;
	char a;
	while (1) {
		scanf_s("%d", &h);
		scanf_s("%d", &m);
		hs += h;
		ms += m;
		if (h==0&&m==0) break;
	}
	hs = hs + ms / 60;
	ms = ms % 60;
	printf(" %d–° ± %d∑÷÷”", hs, ms);
	return 0;
}