#include<bits/stdc++.h>
#define N 100009
using namespace std;
int n,m;
struct node{
	int pox,num;
}a[N];
bool cmp(node a,node b){
	return a.pox<=b.pox;
}
int sum[N];
int left_ser(int t){
	int l=0,r=n+1;
	int mid;
	while(l+1!=r){
		mid=(l+r)/2;
		if(a[mid].pox<t){
			l=mid;
		}else{
			r=mid;
		}
	}
	return r;
}
int righ_ser(int t){
	int l=0,r=n+1;
	int mid;
	while(l+1!=r){
		mid=(l+r)/2;
		if(a[mid].pox<=t){
			l=mid;
		}else{
			r=mid;
		}
	}
	return l;
}
int main()
{
	scanf("%d %d",&n,&m);
	for(int i=1;i<=n;i++){
		scanf("%d %d",&a[i].pox,&a[i].num);
	}
	sort(a+1,a+n+1,cmp);
	for(int i=1;i<=n;i++){
		sum[i]=sum[i-1]+a[i].num;
//		cout<<sum[i]<<" ";
	}
//	cout<<'\n';
	while(m--){
		int l,r;
		scanf("%d %d",&l,&r);
		int l_pox,r_pox;
		l_pox=left_ser(l);
		r_pox=righ_ser(r);
		cout<<sum[r_pox]-sum[l_pox-1]<<"\n";
	}
	return 0;
}
