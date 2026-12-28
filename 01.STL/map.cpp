#include<bits/stdc++.h>
using namespace std;
int main()
{
	//以快速查询点为例
	//定义
	map<pair<int,int>,int> ed;

	//插入
	ed[{1,2}]=1;
	ed.insert({{1,2},2});//不覆盖 
	ed.emplace(make_pair(1,2),1);//不覆盖

	//查询
	ed.count({1,2});//仅返回是否有 
	ed.find({1,2}); //有返回迭代器无则返回end

	//删除
	ed.erase({1,2});

	//访问 
	cout<<ed[{1,2}];
	return 0;
}

