#include<my_lib.h>
void reverse(char *str,int len)
{
	char *st=str;
	char *lt=str+len-1;
	while(st<lt)
	{
		char c=*st;
		*st=*lt;
		*lt=c;
		st++;
		lt--;
	}
}
