x+y = x^y + 2*(x&y) 
x^y = x|y - x&y = (x|y)^(x&y)
//¸ø¶¨x£¬yÇó x/1+x/2+x/3+...+x/y
void sol() {
	cin>>x>>y;
	int ans=0;
	int l=1,r;
	while(l<=y){
		int v=x/l;
		if(v==0) break;
		r=min(x/v,y);
		ans+= v*(r-l+1);
		l=r+1;
	}
	cout<<ans;
}
