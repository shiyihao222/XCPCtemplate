//=====¹þÏ£-¿ª·ÅÑ°Ö·=====// 
int n;
int h[N],null=0x3f3f3f3f;
int get(int x){
	return ((x%N)+N)%N;
}
int find(int x){
	int k=get(x);
	while(h[k]!=null&&h[k]!=x){
		k++;
		if(k==N) k=0;
	}
	return k;
}
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	memset(h,0x3f,sizeof(h));
	cin>>n;
	while(n--){
		string s;int x;
		cin>>s>>x;
		int k=find(x);
		if(s[0]=='I'){
			h[k]=x;
		}else{
			if(h[k]==x) cout<<"Yes\n";
			else cout<<"No\n";
		}
	}
	return 0;
}
