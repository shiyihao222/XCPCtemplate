//-----简易桶-----//
int n;
int a[100009];
int flg[1000009];
//表示当前数在序列中的数量 
void sort_flg(){
	int min_p=1,max_p=1;
	for(int i=1;i<=n;i++){
		if(a[i]<a[min_p]) min_p=i;
		if(a[i]>a[max_p]) max_p=i;
		flg[a[i]++];
	}
	for(int i=min_p;i<=max_p;i++){
		for(int j=1;j<=flg[i];i++){
			cout<<i<<" ";
		}
	}
	return ;
} 
