#include<bits/stdc++.h>
using namespace()
int main()
{
	//定义 
	priority_queue<int> q;//默认大根堆即从大到小排序 
	priority_queue<int,vector<int>,less<int>> q;   //大根堆 
	priority_queue<int,vector<int>,greater<int>> q;//小根堆 
	//插入元素
	q.push(1); 
	//删除队首元素
	q.pop();
	//返回队首元素
	cout<<q.top();
	//返回队列大小
	cout<<q.size();
	//查询队列是否为空
	cout<<q.empty();
	//cmp自定义排序
	struct cmp{
		bool operator() (int x,int y){
			return x<y;
		}
	 };
	priority_queue<int,vector<int>,cmp> q;
	//重载运算符
	struct node{
		int x,y,sum;
		bool operator<(const node &xx) const{
			return sum<xx.sum;
		}
	};
	priority_queue<node> q; 
}
