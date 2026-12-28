//=====kmp=====// 
int n,m;
string s,p;
int ne[M];
vector<int> ans;
int main()
{
	cin>>p;//子串即模式串   j
	cin>>s;//母串   		i
	//求next数组 
	ne[0]=0;//ne为最长公共前后缀长度 
	for(int i=1,j=0;i<p.size();++i){
		while(j&&p[i]!=p[j]) j=ne[j-1];//匹配失败时跳转j   直到匹配成功或者j为0 
		if(p[i]==p[j]) ++j;//匹配成功则右移j 
		ne[i]=j; 		//更新ne 
		cout<<j<<' ';
	}
	cout<<'\n';
	//匹配
	for(int i=0,j=0;i<s.size();++i){
		while(j&&s[i]!=p[j]) j=ne[j-1];
		if(s[i]==p[j]) ++j;
		if(j==p.size()){
			ans.push_back(i-j+1);
			j=ne[j-1];
		} 
	}
	for(auto num : ans){
		cout<<num<<" ";
	} 
	return 0;
} 
