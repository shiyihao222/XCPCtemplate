#include<bits/stdc++.h>
#define ri register int
using namespace std;
typedef long long ll;
ll ans;
ll n;
ll x1,x2,y1,y2;
ll y[210000];//用来离散化 
struct smx
{
	ll y1,y2,x,mark;
	//y1,y2表示这条线段上面的那个点和下面的那个点的y坐标 
	//这里的x在这里不会用到，只是用来排序而已
	//mark表示这条边是入边还是出边 
}line[210000];
bool cmp(smx a,smx b){return a.x<b.x;}//以x坐标进行排序
struct node
{
	ll l,r,lc,rc,c,tag;
	//lc,rc为左儿子和右儿子的编号
	//tag用来判断扫描线扫到下一条线段时还包不包括这个矩形  
}tr[410000];ll len;
void bt(ll l,ll r)//建树 
{
	len++;int num=len;
	tr[num].l=l;tr[num].r=r;tr[num].lc=tr[num].rc=-1;tr[num].c=tr[num].tag=0;
	if(l==r)return ;
	else
	{
		int mid=(l+r)>>1;
		tr[num].lc=len+1;bt(l,mid);
		tr[num].rc=len+1;bt(mid+1,r);
	}
}
void pushup(ll num,ll l,ll r)
{
	if(!tr[num].tag)//如果tag=0 
	{
		if(l==r)tr[num].c=0;//[l,r]表示的是[l,r+1],所以这里的意思是如果l==r+1，那么就意味着它是树最底下的叶子节点，它不会有儿子，又没有被线段覆盖，所以c为0 
		else tr[num].c=tr[tr[num].lc].c+tr[tr[num].rc].c;//虽然这个节点没有覆盖，但它的子节点可能会被覆盖，所以加上自己的儿子节点 
	}
}
void change(ll num,ll l,ll r,ll k)//num为节点编号，l、r为修改范围，k用来修改 
{
	if(l<=tr[num].l&&tr[num].r<=r)
	{
		tr[num].tag+=k; 
		if(tr[num].tag)tr[num].c=y[tr[num].r+1]-y[tr[num].l];//如果tag>0要加上。又因为这里的r其实是r-1的，但离散化的这个y数组却没有这种操作，所以要加1 
		else tr[num].c=0;//tag=0就不加 
		pushup(num,tr[num].l,tr[num].r);//维护 
		return ;
	}
	int lc=tr[num].lc,rc=tr[num].rc;
	int mid=(tr[num].l+tr[num].r)>>1;
	if(r<=mid)change(lc,l,r,k); 
	else if(mid+1<=l)change(rc,l,r,k);
	else change(lc,l,mid,k),change(rc,mid+1,r,k);
	pushup(num,tr[num].l,tr[num].r);//维护 
}
int main()
{
	scanf("%lld",&n);
	for(ri i=1;i<=n;i++)
	{
		scanf("%lld%lld%lld%lld",&x1,&y1,&x2,&y2);
		y[(i<<1)-1]=y1;y[i<<1]=y2;//离散化 
		line[(i<<1)-1]=(smx){y1,y2,x1,1};line[i<<1]=(smx){y1,y2,x2,-1};//记录线段 
	}
	n<<=1;//一个矩形就有两条线段 
	sort(y+1,y+n+1);//离散化操作 
	sort(line+1,line+n+1,cmp);//按照x坐标的大小顺序来排序 
	int cnt=unique(y+1,y+n+1)-(&y[1])-1;//去重操作计算有多少个不同的y，也就是这个图象有几个y。因为区间[l,r]表示的是[l,r+1]，所以区间[l,r-1]实际上是[l,r]，所以总区间长度cnt要多减一个1 
	bt(1,cnt);//建树 
	for(ri i=1;i<n;i++)//开始扫描，面积并中扫描到n-1条线段即可
	{
		y1=lower_bound(y+1,y+cnt+2,line[i].y1)-y;//当前这条线段的y1坐标的离散值 ，表示线段的y1是在线段树的第(离散值)个节点 
		y2=lower_bound(y+1,y+cnt+2,line[i].y2)-y-1;//当前这条线段的y2坐标的离散值，表示线段的y2是在线段树的第(离散值)个节点，同时为了实际上是求[l,r],所以我们要求的是[l,r-1]，所以这里要减1 
		change(1,y1,y2,line[i].mark);//修改
		ans+=tr[1].c*(line[i+1].x-line[i].x);//ans记录当前扫到的面积
	}
	printf("%lld\n",ans);//输出ans 
	return 0;
}

