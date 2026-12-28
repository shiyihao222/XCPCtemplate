//-----二分查找-----//
/*对单调序列查找某一值 */ 
int a[100009],n;
bool cheak(int mid,int t){//左区间满足的条件 
	if(a[mid]<t) return 1;
	else return 0; 
} 
int ser(int l,int r,int t)
{
	int mid;l--,r++;
	while(l+1!=r){
		mid=(l+r)/2;//更新mid 
		//若mid满足左区间条件则向右查找 
		if(cheak(mid,t)){
			l=mid;
		}else{
			r=mid;
		}
	}
	return r;//根据所需值返回l,r 
}
//-----浮点数二分-----//
double dou_ser(double n){
	double l=-100009,r=100009;
	double mid;
	while(abs(l-r)>1e-7){//精度小于1e-7时结束 
		mid=(l+r)/2;
		if(mid*mid*mid<n){
			l=mid;
		}else{
			r=mid;
		}
	}
	return r;
}
