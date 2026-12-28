//-----归并排序-----// 
int a[100001],tmp[100001];
void mer_sort(int a[],int l,int r){
	if(l>=r) return ;//分到只有一个元素 
	int mid=(l+r)>>1;
	mer_sort(a,l,mid);
	mer_sort(a,mid+1,r);
	
	int i=l,j=mid+1,k=0;//归并 
	while(i<=mid&&j<=r){
		//对于两个数组哪个小先放哪个 
		if(a[i]<=a[j]){
			tmp[++k]=a[i++];
		}else{//若要求逆序数在此加上 sum+=mid-i+1; 即可 
			tmp[++k]=a[j++]; 
		}
	}
	//检查剩余元素
	while(i<=mid) tmp[++k]=a[i++]; 
	while(j<=r) tmp[++k]=a[j++];
	for(int i=l,j=1;i<=r;i++,j++){//赋值给原数组 
		a[i]=tmp[j];
	}
}
