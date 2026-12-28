//=====区间DP=====// 
/*成为回文串的最小插入次数*/
void dfs(string s,int l,int r) {
	if(l==r){
		return 0;
	}else if(l+1==r){
		return s[l]==s[r]?0:1;
	}else{
		if(s[l]==s[r]){
			return dfs(s,l+1,r-1);
		}else{
			return min(dfs(s,l+1,r),dfs(s,l,r-1))+1;
		}
	}
}

