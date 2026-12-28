//使用d1,d2构造b使|b-a|最小 
//构造大于a的最小整数b
//和小于a的最大整数b 
string s;
int a,n;
int d1,d2;
int ans=1e17+9;
void sol() {
	int t;
	cin>>t;
	while(t--){
		s.clear();
		cin>>s>>n;
		cin>>d1>>d2;
		a=0;
		ans=1e17+9;
		for(int i=0;i<s.size();i++){
			a*=10;
			a+=s[i]-'0';
		}
		if(a==0){
			cout<<d1<<'\n';
			continue;
		}
		int rel=0;
		for(int i=0;i<s.size();i++){
			rel*=10;
			int x=s[i]-'0';
			//如果有相等的则倾向先使用相等的 
			if(d1==x){
				rel+=d1;
			}else if(d2==x){
				rel+=d2;
			}else {
				//否则构造 
				int cnt=rel;
				int pox=i;
				//构造大于a的最小数
				if(d1>x){
					rel+=d1;
					i++;
					for(;i<s.size();i++){
						rel*=10;
						rel+=d1;
					}
				}else if(d2>x){
					rel+=d2;
					i++;
					for(;i<s.size();i++){
						rel*=10;
						rel+=d1;
					}
				}else{
					//找前面用d1的位改成d2，后面全用d1 
					i--;
					rel/=10;
					while(i>=0&&s[i]-'0'!=d1){
						rel/=10;
						i--;
					}
					if(i>=0){
						rel-=(rel%10);
						rel+=d2;
						i++;						
						for(;i<s.size();i++){
							rel*=10;
							rel+=d1;
						}
					}else{
						rel=0;
						if(d1!=0) rel+=d1;
						else rel+=d2;
						for(i=0;i<s.size();i++){
							rel*=10;
							rel+=d1;
						}
					}
				}
				ans=abs(a-rel);
				rel=cnt;
				i=pox;
				//构造比a小的最大数
				if(d2<x){//优先用d2 
					rel+=d2;
					i++;
					for(;i<s.size();i++){
						rel*=10;
						rel+=d2;
					}
				}else if(d1<x){//先用d1再用d2 
					rel+=d1;
					i++;
					for(;i<s.size();i++){
						rel*=10;
						rel+=d2;
					}
				}else{//回溯找d2换成d1,后面全用d2 
					i--;
					rel/=10;
					while(i>=0&&(s[i]-'0')!=d2){
						rel/=10;
						i--;
					}
					if(i>=0){
						rel/=10;
						rel*=10;
						rel+=d1;
						i++;
						for(;i<s.size();i++){
							rel*=10;
							rel+=d2;
						}
					}else if(a>9){
						rel=0;
						for(i=1;i<s.size();i++){
							rel*=10;
							rel+=d2;
						}
					}else{
						rel=INF;
					}
				}
//				cout<<ans<<" "<<rel<<'\n';
				ans=min(ans,abs(a-rel));
				break;
			}
		}
		ans=min(ans,abs(rel-a));
		cout<<ans<<'\n';
	}
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(0);
	sol();
	return 0;
}
/*
4
0 2
0 1
11 2
1 2
222 2
3 4
3333 2
6 7

4
9900 2
8 9 
9987 2
8 9
1000 2
8 9
9999 2
0 1

3
5555 2
6 7
5555 2
5 6
5555 2
3 4

1
1 2
8 9
*/
