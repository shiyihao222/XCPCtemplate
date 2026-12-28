#include<bits/stdc++.h>
using namespace std;
int main()
{
	//定义 
	string s;
	string s1="123";
	string s(s1);   //用s1定义相当于复制s1 
	//输入
	cin>>s;         //输入到空格或换行符 
	getline(cin,s); //输入到换行符
	scanf("%s",&s); 
	s.insert();     //s.insert(插入位置,插入字符串)
			        //s.insert(插入位置,字符串,左边界,右边界)
			        //s.insert(插入位置,插入个数,插入元素)
	s.push_back(a)  //在尾部添加字符
	s+=s1;          //在尾部添加字符串s1
	s.replace();    //s.replace(替换位置,替换长度,字符串)
				    //s.replace(替换左边界,替换右边界,字符串,字符串左边界,字符串右边界)	
					//s.replace(替换左边界,替换右边界,字符个数,字符) 
	s.assign(s1)    //复制s1
	s=s.copy() 		//s.copy(字符数组,长度,位置)将字符串s中从指定位置复制指定长度到字符数组//会覆盖字符数组之前的元素 
	//删除
	s.erase()   	//s.erase(int)删除下标int及以后的所有元素 
					//s.erase(i,l)删除下标i及以后的l个元素 
					//s.erase(l,r)l,r为迭代器/从下标l开始删除到下标r前一个元素 
	s.clear();   	//删除所有字符
	//查找
	s.find()		//s.find('');查找字符返回第一次出现的下标 
					//s.find("");查找字符串 
					//s.find("",1)从下标1开始查
					//s.rfind("")返回返回字符串最后一次出现的位置
	//计数
	s.count()		//s.count('')查找某字符出现的次数
	count(,,'')		//count(l,r,'')查找在l到r区间内某字符或某字符串出现的次数 
	//计算长度
	cout<<s.size();//包含空格和换行符 
	cout<<s.length();
	//下标访问
	cout<<s[0];
	//获取 
	s.substr();		//s.substr(1,2)//返回字符串从下标1开始的2个字符 
					//s.substr(1)返回下标1及以后的字符串 
	cout<<s;
	for(int i=0;i<=s.size();i++){
		cout<<s[i];
	}
	//逆序 
	reverse(s.begin(),s.end());//整体逆序
	reverse(s.begin()+l,s.begin()+r);//从下标l到r的前一个字符逆序 
	//判断数字
	isdigit()
	//判断小写字母
	islower() 
	//判断大写字母
	isupper() 
	return 0;
}
