#include<string.h>
#include<stdio.h>
int main()
{
	char str[]="hihello";
	int len=strlen(str);
	reverse(str,len);
	printf("%s",str);
}
