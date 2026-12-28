/* 洛谷P1382楼房
给定n个矩形描述为h，l，r。
求出这n个矩形重合出的轮廓线 
把每个区间分成两条线处理 
对于每条线考虑是否要输出当前点和交叉点 
*/ 
int n,idx;
struct node{
	int pox,h,k;
	//k表示出边类型 1入边/2出边 
	bool operator<(const node t)const{
		if(pox!=t.pox) return pox<t.pox;
		if(k!=t.k) return k<t.k;
		if(k==1) return h>t.h;//入边先考虑高的 
		else return h<t.h;//出边要先删去矮的 
	}
}a[2*N];
void sol(){
	cin>>n;
	for(int i=1;i<=n;i++){
		int h,l,r;
		cin>>h>>l>>r;
		a[++idx]={l,h,1};
		a[++idx]={r,h,2};
	}
	sort(a+1,a+idx+1);//排序 
	vector<PII> ans;//记录答案 
	multiset<int> ms;//记录前面所有未结束的入边的高度 
	for(int i=1;i<=idx;i++){
		if(a[i].k==1){
			//入边 
			if(ms.empty()){
				//新入边 
				ans.pb({a[i].pox,0});//交叉点 
				ans.pb({a[i].pox,a[i].h});//当前点 
			}else if(*ms.rbegin()<a[i].h){
				//如果这是新的高入边 
				ans.pb({a[i].pox,*ms.rbegin()});//交叉点 
				ans.pb({a[i].pox,a[i].h});//当前点 
			}
			ms.insert(a[i].h);//加入新的入边 
		}else{
			//出边 
			if(*ms.rbegin()==a[i].h){
				if(ms.count(a[i].h)==1){
					//没有重边时 
					ms.erase(a[i].h);
					ans.pb({a[i].pox,a[i].h});//当前点 
					ans.pb({a[i].pox,ms.size() ? *ms.rbegin():0});//与次大值相交 
				}else{
					ms.erase(ms.find(a[i].h));//结束一个 
				}
			}else{
				ms.erase(ms.find(a[i].h));//结束 
			}
		}
	}
	cout<<ans.size()<<"\n";
	for(int i=0;i<ans.size();i++){
		cout<<ans[i].fi<<" "<<ans[i].se<<'\n';
	}
}
