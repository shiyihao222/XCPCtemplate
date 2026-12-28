//=====拉链法=====//
int n;
int h[N];
int e[N],ne[N],idx=0; 
int get_k(int x){//计算哈希值 
	int k=0;
	k=((x%N)+N)%N;//保证k为小于N大于0的数
	return k;	
}
void insert(int x){
	int k=get_k(x);
	e[++idx]=x;ne[idx]=h[k];h[k]=idx;
}
bool find(int x){
	int k=get_k(x);
	for(int i=h[k];i!=-1;i=ne[i]){
		if(e[i]==x) return true;
	}
	return false;
}
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	int n;
	cin>>n;
	memset(h,-1,sizeof(h));
	while(n--){
		string s;
		int x;
		cin>>s>>x;
		if(s[0]=='I'){
			insert(x);
		}else{
			if(find(x)) cout<<"Yes\n";
			else cout<<"No\n";
		}
	}
	return 0;
} 
