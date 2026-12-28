vector<int> ans;
bool flg[N]//标记i是否被使用 
bool get(int n,int k){//使用n排列中的数构造数k 
	for(int i=n;i>=1;i--){
		if(k>=i){
			k-=i;
			ans.push_back(i);
			flg[i]==1;
		}
		if(k==0) break;
	}
	if(k==0) return 1;//构造成功 
	else return 0;
} 
