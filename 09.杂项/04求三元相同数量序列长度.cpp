/*给定序列 仅包含0,1,2
求满足0,1,2三个数的数量都相等的最长子序列
对于区间[l+1,r]内的数有
cnt0 = sum[r][0]-sum[l][0]
cnt1 = sum[r][1]-sum[l][1]
cnt2 = sum[r][2]-sum[l][2]
*/
#include<bits/stdc++.h>
#define PII pair<int,int>
#define fi first
#define se second
#define pb push_back
#define bg begin
#define ed end
#define INF 0x3f3f3f3f
#define N 100009
#define all(x) (x).begin(),(x).end()
#define int long long 
using namespace std;
int n;
string s;
int sum[200009][3];
map<PII,int> mp;
void sol() {
	cin>>n;
	cin>>s;
	s.insert(0,1,'*');
	//求前缀和 
	int ans=0;
	mp[{0,0}]=0;
	for(int i=1;i<=n;i++){
		sum[i][0]=sum[i-1][0];
		sum[i][1]=sum[i-1][1];
		sum[i][2]=sum[i-1][2];
		sum[i][s[i]-'0']++;
		int cnt0=sum[i][0]-sum[i][1];
		int cnt1=sum[i][1]-sum[i][2];
		if(mp.count({cnt0,cnt1})){
			ans=max(ans,i-mp[{cnt0,cnt1}]);
		}else{
			mp[{cnt0,cnt1}]=i;
		}
	}
	cout<<ans;
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(0);
	sol();
	return 0;
}
/*
10
0011220121

5
01212
*/ 