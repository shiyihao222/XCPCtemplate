#include<bits/stdc++.h>
using namespace std;
int main()
{
	//定义 
	unordered_set<string> s;
	//插入元素 
	s.insert("123");
	s.insert("1234");
	//查询元素 
	cout<<s.count("123");
	cout<<(s.find("123")!=s.end());
	//删除元素
	s.erase("123"); 
	return 0;
}
