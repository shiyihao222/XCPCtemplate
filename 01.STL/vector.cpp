#include<bits/stdc++.h>
using namespace std;
int main()
{
	//定义 
	vector<int> a(10);//定义10个元素的向量 
	
	vector<int> a(10,1);//定义10个元素的向量且初值均为1 
	
	vector<int> a(b);//用b向量创建a向量 
	
	vector<int> a(b.begin(),b.begin+3);//用b向量丛0到0+3创建a向量

	iota(a.begin(),a.end(),0);//给a赋值为0,1,2,3,4...
	
	//插入
	a.insert(a.begin(),2,1);//在0的位置插入两个1
	
	a.push_back(1);//在队尾插入1
	
	//删除 
	a.pop_back();//删除队尾元素
	
	//访问
	cout<<a.front();//返回队首元素
	
	cout<<a.back();//返回队尾元素 
	
	cout<<a.empty();//返回向量是否为空
	
	swap(b);//交换a,b所有元素
	
	return 0;
 } 
