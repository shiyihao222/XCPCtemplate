//-----哈夫曼树-----//
/*对n堆果子合并为一堆
每次选择任意两堆 权值为两堆之和
求最小权值 
贪心每次选择最小的两堆合并 
*/ 
priority_queue<int,vector<int>,greater<int>> heap;
for(int i=1;i<=n;i++) int x;cin>>x;heap.push(x);
while(heap.size()!=1){
		int x,y;
		x=heap.top();heap.pop();
		y=heap.top();heap.pop();
		ans+=(x+y);
		heap.push(x+y);
}
