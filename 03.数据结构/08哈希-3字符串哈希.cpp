//=====字符串哈希=====//
#define Ull unsigned long long 
const int N=1e6+10;
const Ull P=131;//P为131或13331并与2的64幂取余	ULL溢出即为取余 
Ull h[N],p[N];//h存储前缀的哈希值 
int n,m;
string s;
void init(){
	p[0]=1;
	for(int i=1;i<=n;i++){
		h[i]=h[i-1]*P+s[i-1];//给前缀进位并加上该位 
		p[i]=p[i-1]*P;		//计算进位
	}
}
Ull get(int l,int r){
	return h[r]-h[l-1]*p[r-l+1];//h[r]的哈希值减去前缀的进位
}
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>n>>m>>s;
	init();
	int l1,l2,r1,r2;
	while(m--){
		cin>>l1>>r1>>l2>>r2;
		if(get(l1,r1)==get(l2,r2)) cout<<"Yes\n"; 
		else cout<<"No\n";
	}
	return 0;
} 
