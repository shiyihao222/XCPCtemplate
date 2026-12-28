//-----容斥原理-----//
/*
对于集合A,B求A u B 
则有S = A + B - (AnB)
推广到m个集合有 
S = c(m,1) - c(m,2) + c(m,3) ... +/-c(m,m)= 1
对于m个元素遍历所有选法可使用二进制 
*/ 
void sol(){
	cin>>m;
	//m个元素所有非空选法有2^m-1种
	//遍历所有选法 
	int rel=0;
	for(int i=1;i< 1<<m;i++){
		int t=0,cnt=0;
		for(int j=1;j<=m;j++){
			if(i>>(j-1)&1){
				//选择该位
				cnt++;
			}
		}
	}
}
