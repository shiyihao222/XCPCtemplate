//------快速排序-----// 
void qui_sort(int l,int r)
{
	int i=l,j=r,mid=a[(l+r)/2];
	do{
		while(a[i]<mid) i++;
		while(a[j]>mid) j--;
		if(i<=j){
			swap(a[i],a[j]);
			i++;
			j--;
		}
	}while(i<=j);
	if(l<j) quick_sort(l,j);
	if(r>i) quick_sort(i,r);
}
void qui_sort(int a[],int l,int r)
{
	if(l>=r) return ;
	int i=l-1,j=r+1,mid=a[(l+r)/2];
	while(i<j){
		//找到第一个大于等于mid的a的下标 
		while(a[++i]<mid) ;
		//找到第一个小于等于mid的a的下标 
		while(a[--j]>mid) ;
		//如果合法则交换 
		if(i<j)	swap(a[i],a[j]);
	}
	qui_sort(a,l,j);
	qui_sort(a,j+1,r);
}
