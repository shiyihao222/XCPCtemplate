//=====字典树=====// 
struct Tire{
	struct tire{
		int son[26],cnt;//son存的是子节点的下标 cnt为以该节点结尾的字符串数量 
	}pool[N];
	int idx=1;
	void insert(const string& s){
		int p=0;//父节点 		头节点为0 
		for(int i=0;i<s.size();i++){
			int ch=s[i]-'a';
			if(!pool[p].son[ch]) pool[p].son[ch]=++idx;//判断该点是否存在 
			p=pool[p].son[ch];//更新父节点 
		}
		pool[p].cnt++;//更新结尾标志 
	}
	int find(const string& s){
		int p=0;
		for(int i=0;i<s.size();i++){
			int ch=s[i]-'a';
			if(!pool[p].son[ch]) return 0;
			p=pool[p].son[ch];
		}
		return pool[p].cnt;
	}
}tr;
int sol()
{
	string s;
	cin>>s;
	tr.insert(s);
	cout<<tr.find(s); 
}
