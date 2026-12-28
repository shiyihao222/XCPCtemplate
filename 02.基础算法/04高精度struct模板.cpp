#include <bits/stdc++.h>
using namespace std;

struct Bigint {
	vector<int> d;//低位在前
	//默认构造
	Bigint() {
		d.push_back(0);
	}
	//使用int构造
	Bigint(int x) {
		if (x == 0) {
			d.push_back(0);
			return;
		}
		while (x) {
			d.push_back(x % 10);
			x /= 10;
		}
	}
	//使用string构造
	Bigint(const string &s) {
		for (int i = s.size() - 1; i >= 0; --i)
			d.push_back(s[i] - '0');
		strip();
	}
	//去除前导零
	void strip() {
		while (d.size() > 1 && d.back() == 0) d.pop_back();
	}
	//Bigint+Bigint
	Bigint operator+(const Bigint &b) const {
		Bigint c;//声明结果
		c.d.clear();
		int carry = 0;//当前寄存数
		int n = max(d.size(), b.d.size());
		for (int i = 0; i < n || carry; ++i) {
			int t = carry;
			//加当前位的数
			if (i<d.size()) t+= d[i];
			if (i<b.d.size()) t+= b.d[i];
			//存到结果中
			c.d.push_back(t % 10);
			//清除当前已加过的值
			carry = t / 10;
		}
		c.strip();
		return c;
	}
	//Bigint-Bigint
	Bigint operator-(const Bigint &b) const {
		Bigint c = *this;
		for (int i = 0, borrow = 0; i < (int)c.d.size(); ++i) {
			c.d[i] -= borrow;
			if (i < (int)b.d.size()) c.d[i] -= b.d[i];
			if (c.d[i] < 0) {
				c.d[i] += 10;
				borrow = 1;
			} else borrow = 0;
		}
		c.strip();
		return c;
	}
	//乘int  
	Bigint operator*(int k) const {
		if (k == 0) return Bigint(0);
		Bigint c;
		c.d.clear();
		long long carry = 0;
		for (int i = 0; i < (int)d.size() || carry; ++i) {
			if (i < (int)d.size()) carry += 1LL * d[i] * k;
			c.d.push_back(carry % 10);
			carry /= 10;
		}
		c.strip();
		return c;
	}
	//重写输出
	friend ostream& operator<<(ostream &os, const Bigint &a) {
		for (int i = a.d.size() - 1; i >= 0; --i) os << a.d[i];
		return os;
	}
};
int main() {
	Bigint a(1);
	Bigint b(2);
	cout<<b*2;
	return 0;
}
