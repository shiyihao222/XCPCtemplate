//-----冒泡排序-----//  
int a[100001];
void mao_sort(int i,int n)
{
	for(i=1;i<=n;i++){
		for(int j=2;j<=n;j++){
			if(a[j]<a[j-1]){
				//如果后面的数小于前面的数则交换这两个数
				swap(a[j],a[j-1]);
			}
		}
	}
	return;
}
