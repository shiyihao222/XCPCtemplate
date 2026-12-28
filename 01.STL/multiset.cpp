#include<bits/stdc++.h>
using namespace std;
signed main()
{
	//创建 
	multiset<int> ms;
	//插入元素
	ms.insert(7); 
	//删除元素
	ms.erase(x);//删除所有的x
	ms.erase(ms.find(x))//删除一个x 
	//查询元素 
	ms.count(x);//返回x元素的个数
	*ms.rbegin();//返回ms中的最大值 
	*ms.begin();//返回ms中的最小值 
	return 0;
 } 
