#include<bits/stdc++.h>
using namespace std;
int main()
{
	// ========== 定义 ==========
	set<int> s;                          // 定义空的 set（自动去重 + 升序）
	
	set<int> s = {1, 2, 3};              // 用初始化列表定义
	
	set<int> s2(s);                      // 用另一个 set 创建（拷贝）
	
	set<int> s3(s.begin(), s.end());     // 用区间创建
	
	
	// ========== 插入 ==========
	s.insert(5);                         // 插入元素 5（重复元素自动忽略）
	s.insert({7, 8, 9});                 // 插入多个元素
	
	// ========== 删除 ==========
	s.erase(5);                          // 删除值为 5 的元素（不存在也不报错）
	s.erase(s.begin());                  // 删除迭代器指向的元素
	s.erase(s.begin(), s.end());         // 删除区间（清空）
	s.clear();                           // 清空整个 set
	
	// ========== 查找 ==========
	s.find(5);                           // 返回迭代器；找不到返回 s.end()
	s.count(5);                          // 返回 0 或 1（set 中元素唯一）
	
	// ========== 访问（set 不支持下标 []）==========
	*s.begin();                          // 最小元素（首元素）
	*prev(s.end());                      // 最大元素（尾元素）
	*s.rbegin();                         // 最大元素（反向迭代器）
	
	// ========== 容量 ==========
	s.empty();                           // 是否为空，返回 bool
	s.size();                            // 元素个数
	
	// ========== 交换 ==========
	s.swap(s2);                          // 交换 s 和 s2 所有元素
	
	// ========== 遍历 ==========
	for (int x : s) cout << x << " ";    // 范围 for（升序）
	
	for (auto it = s.begin(); it != s.end(); ++it)  // 迭代器遍历
		cout << *it << " ";
	
	// ========== 常用操作（set 有序特性）==========
	// lower_bound(x)：第一个 >= x 的位置
	// upper_bound(x)：第一个 >  x 的位置
	auto it1 = s.lower_bound(5);
	auto it2 = s.upper_bound(5);
	if (it1 != s.end()) cout << *it1;
	
	// 删除指定值的所有出现（set 中最多 1 个）
	s.erase(s.find(5));                  // 通过 find 删除
	
	return 0;
}