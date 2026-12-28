/*187. 导弹防御系统
IDA* 当题目中出现答案不超过某一值时考虑使用迭代加深 
每次尝试放入上升子序列和下降子序列
对于上升子序列的队列一定满足单调递减 
此时数应放在最大的端点后 
即越小的端点 能够放的值更多 所以应贪心放在最大的端点上
下降子序列亦然 
由于答案较小 可使用迭代加深 从1开始尝试查看当前答案是否成立 
*/
int n;
int a[59];
//存放每个单调子序列的最后一个端点值 
int up[59],upt,down[59],dwt;
//按照k为答案尝试查找 
int dfs(int t,int depth){
	//如果当前搜索的答案已经比目标大则没必要继续搜 
	if(upt+dwt>depth) return false;
	if(t==n+1){
		//当前depth存在答案 
		return true;
	}
	//先尝试放入上升序列中
	//遍历贪心选择最大的组加入 
	int idx=1;
	while(idx<=upt&&up[idx]>=a[t]){
		idx++;
	} 
	if(idx>upt){//若当前数比所有数都小则需新开一组 
		up[++upt]=a[t];
		if(dfs(t+1,depth)) return true;
		upt--;
	}else{//修改值继续向下搜 
		int temp=up[idx];//用于回溯 
		up[idx]=a[t];
		if(dfs(t+1,depth)) return true;
		up[idx]=temp;
	}
	//尝试放入下降子序列
	idx=1;
	while(idx<=dwt&&down[idx]<=a[t]){
		idx++;
	} 
	if(idx>dwt){//若当前数比所有数都大则需新开一组 
		down[++dwt]=a[t]; 
		if(dfs(t+1,depth)) return true;
		dwt--;
	}else{
		int temp=down[idx];
		down[idx]=a[t];
		if(dfs(t+1,depth)) return true;
		down[idx]=temp;
	}
	return false;
} 
void sol() {
	while(true){
		//更新全局值 
		cin>>n;
		if(n==0) return ;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=n;i++){
			upt=0;
			dwt=0;
			if(dfs(1,i)){//尝试当前答案是否成立 
				cout<<i<<'\n';
				break;
			}
		}
	}
}
