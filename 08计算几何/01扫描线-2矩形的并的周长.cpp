
#include<cstdio>
#include<algorithm>
#define ri register int
using namespace std;
int ans;
int n;
int x1,x2,y1,y2;
int x[11000],y[11000];
struct smx
{
	int zb1,zb2,h,mark;
}line1[11000],line2[11000];
bool cmp(smx a,smx b)
{
	if(a.h==b.h)return a.mark>b.mark;//重合时让入边先
	return a.h<b.h;
}
struct node
{
	int c,tag;
}tr1[41000],tr2[41000];
//下面这两个扫描线(从上到下，从左到右)框架基本一样，略显冗杂 
void pushup1(int num,int l,int r)
{
	if(!tr1[num].tag)
	{
		if(l==r)tr1[num].c=0;
		else tr1[num].c=tr1[num<<1].c+tr1[num<<1|1].c;
	}	
}
void pushup2(int num,int l,int r)
{
	if(!tr2[num].tag)
	{
		if(l==r)tr2[num].c=0;
		else tr2[num].c=tr2[num<<1].c+tr2[num<<1|1].c;
	}	
}
void change1(int x1,int x2,int k,int num,int l,int r)
{
	if(x1<=l&&r<=x2)
	{
		tr1[num].tag+=k;
		if(tr1[num].tag)tr1[num].c=x[r+1]-x[l];
		else tr1[num].c=0;
		pushup1(num,l,r);
		return ;
	}
	int mid=(l+r)/2;
	if(x1<=mid)change1(x1,x2,k,2*num,l,mid);
	if(mid+1<=x2)change1(x1,x2,k,2*num+1,mid+1,r);
	pushup1(num,l,r);
}
void change2(int y1,int y2,int k,int num,int l,int r)
{
	if(y1<=l&&r<=y2)
	{
		tr2[num].tag+=k;
		if(tr2[num].tag)tr2[num].c=y[r+1]-y[l];
		else tr2[num].c=0;
		pushup2(num,l,r);
		return ;
	}
	int mid=(l+r)/2;
	if(y1<=mid)change2(y1,y2,k,2*num,l,mid);
	if(mid+1<=y2)change2(y1,y2,k,2*num+1,mid+1,r);
	pushup2(num,l,r);
}
int main()
{
	scanf("%d",&n);
	for(ri i=1;i<=n;i++)
	{
		scanf("%d%d%d%d",&x1,&y1,&x2,&y2);
		x[(i<<1)-1]=x1;x[i<<1]=x2;
		y[(i<<1)-1]=y1;y[i<<1]=y2;
		line1[(i<<1)-1]=(smx){x1,x2,y1,1};line1[i<<1]=(smx){x1,x2,y2,-1};
		line2[(i<<1)-1]=(smx){y1,y2,x1,1};line2[i<<1]=(smx){y1,y2,x2,-1};	
	}	
	n<<=1;
	sort(x+1,x+n+1);sort(y+1,y+n+1);
	sort(line1+1,line1+n+1,cmp);
	sort(line2+1,line2+n+1,cmp);
	int len1=unique(x+1,x+n+1)-(&x[1])-1;
	int len2=unique(y+1,y+n+1)-(&y[1])-1;
	for(ri i=1;i<=n;i++)//要遍历每一条线段 
	{
		int t;
		t=tr1[1].c;//记录上一次覆盖长度 
		x1=lower_bound(x+1,x+len1+2,line1[i].zb1)-x;
		x2=lower_bound(x+1,x+len1+2,line1[i].zb2)-x-1;
		change1(x1,x2,line1[i].mark,1,1,len1);
		ans+=abs(tr1[1].c-t); 
		t=tr2[1].c;//同上 
		y1=lower_bound(y+1,y+len2+2,line2[i].zb1)-y;
		y2=lower_bound(y+1,y+len2+2,line2[i].zb2)-y-1;
		change2(y1,y2,line2[i].mark,1,1,len2);
		ans+=abs(tr2[1].c-t);
	}
	printf("%d\n",ans);
	return 0;
}

