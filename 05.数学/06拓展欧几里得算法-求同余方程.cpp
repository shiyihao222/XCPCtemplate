//-----拓展欧几里得算法-----//
/*裴蜀定理  对于正整数a,b有整数x，y使得
a*x+b*y = gcd(a,b)
对于gcd(b,a%b) 有 b*x1 + (a % b)*y1 = gcd(b, a%b) = gcd(a,b)
要求 a*x+b*y 则对上式整理可得
b*x1 + (a-(a/b)*b)*y1
a*y1 + b*(x1-(a/b)*y1)
x = y1
y = x1-(a/b)*y1
反向传参时
x=y1 y=x1 
*/
int exgcd(int a,int b,int &x,int &y){
	if(b==0){
		x=1,y=0;//b==0时有 a*1 + b*0 =gcd(a,b)
		return a;//返回gcd值 
	}else{
		int d=exgcd(b,a%b,y,x);//x=y1 y=x1 
		y-=(a/b)*x;//y = x1-(a/b)*y1
		return d;
	} 
}
//-----求线性同余方程-----//
/*给定a,b,m 
求满足a*x ≡b*(mod m)的x 
即求 a*x-m*k = b 而由裴蜀定理 a*x+b*y = gcd(a,b)
当b为gcd(a,m)的倍数时存在答案 
*/ 
int sol(int a,int b,int m){
	int x,y;
	int d=exgcd(a,m,x,y);
	if(b%d==0){//存在答案 
		cout<<d*(b/d)%m<<'\n';
	}else{
		cout<<"impossible\n";
	}
}
