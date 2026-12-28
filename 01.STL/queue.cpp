#include<iostream>
#include<queue>
using namespace std;
int main()
{
	//定义
	queue<int> q;
	//插入元素
	q.push(1);
	q.push(2);
	q.push(3); 
	//删除队首元素
	q.pop();
    //取出队首元素
	cout<<q.front()<<endl;
	//返回队列最后一个元素
	cout<<q.back()<<endl; 
	//查询队列大小
	cout<<q.size()<<endl;
	//查询队列是否为空
	cout<<q.empty()<<endl; 
	
 } 
