#include<bits/stdc++.h>
using namespace std;
int main()
{
	deque<int> q;//定义
	
	q.push_front(1);//队首插入元素
	
	q.push_back(1);//队尾插入元素
	
	q.insert(q.begin(),1);//在0的位置插入1
	
	q.insert(q.begin(),2,1)//在0的位置插入两个1
	 
	q.pop_front();//队首删除元素
	
	q.pop_back();//队尾删除元素
	
	q.erase();//删除元素 
	
	cout<<q.front();//返会队首元素
	
	cout<<q.back();//返回队尾元素
	
	cout<<q.size(); //返回队列大小
	
	cout<<q.empty();//查询队列是否为空
	 
	q.clear();//清空元素
	
	cout<<q.at(1)//返回位于1的元素
	 
	return 0; 
 } 
