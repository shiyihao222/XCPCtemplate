#include<bits/stdc++.h>
using namespace std;
int main()
{
	list<int> lis;//定义
	
	lis.insert();//插入元素
	
	lis.push_front();//在队首插入元素
	
	lis.push_back();//在队尾插入元素
	
	lis.erase();//删除元素
	
	lis.pop_front();//删除队首元素
	
	lis.pop_back();//删除队尾元素
	
	lis.sort(cmp);//排序
	
	//遍历
	auto itm=lis.begin();
	while(itm!=lis.end()){
		itm++;
	} 
	 return 0;
}
