#include<stdio.h>
int main()
{
  int n=37,da=100,xiao=0,m;
  for(int i=1; i<=100; i++)
  {
    m=(da+xiao)/2;
    if(m>n)
    {
      printf("%d 大",m);
      da=m;
    }
    else if(m<n)
    {
      printf("%d 小",m);
      xiao=m;
    }
    else
    {
      printf("%d 正确",m);
      break;
    }
  }
  return 0;
}
