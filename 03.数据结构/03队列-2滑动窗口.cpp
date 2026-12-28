//=====单调队列-滑动窗口 =====// 
int n,k;
int a[1000009];
int q[1000009];//存区间答案的下标
int hh=0,tt=-1;
void sol() {
	cin>>n>>k;
	for(int i=1; i<=n; i++) {
		cin>>a[i];
	}
	for(int i=1; i<=n; i++) {
		//弹出队头不在窗口中的值
		while(hh<=tt&&q[hh]<=i-k) hh++;
		//弹出队尾没有当前元素更优的值
		while(hh<=tt&&a[q[tt]]>=a[i]) tt--;
		//加入当前元素
		q[++tt]=i;
		if(i-k>=0) cout<<a[q[hh]]<<" ";
	}
	cout<<'\n';
	hh=-1;tt=0;
	memset(q,0,sizeof(q));
	for(int i=1; i<=n; i++) {
		while(hh<=tt&&q[hh]<=i-k) hh++;
		while(hh<=tt&&a[q[tt]]<=a[i]) tt--;
		q[++tt]=i;
		if(i-k>=0) cout<<a[q[hh]]<<" ";
	}
}
