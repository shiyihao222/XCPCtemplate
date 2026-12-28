#include<bits/stdc++.h>
using namespace std;
struct node{
    string s;
    int last;
    int cnt;
}; 
vector<int> ed[10];
void init(){
    ed[1].push_back(2),ed[1].push_back(4);
    ed[2].push_back(1),ed[2].push_back(3),ed[2].push_back(5);
    ed[3].push_back(2),ed[3].push_back(6);
    ed[4].push_back(1),ed[4].push_back(5),ed[4].push_back(7);
    ed[5].push_back(2),ed[5].push_back(4),ed[5].push_back(6),ed[5].push_back(8);
    ed[6].push_back(3),ed[6].push_back(5),ed[6].push_back(9);
    ed[7].push_back(4),ed[7].push_back(8);
    ed[8].push_back(5),ed[8].push_back(7),ed[8].push_back(9);
    ed[9].push_back(6),ed[9].push_back(8);
}
unordered_set<string> has;
int main()
{
    init();
    string s=" ";
    for(int i=1;i<=9;i++){
        char c;
        cin>>c;
        s.push_back(c);
    }
    for(int i=1;i<s.size();i++){
    	if(s[i]=='x') s[i]='9';
	}
    queue<node> q;
    q.push({s,0,0});
    has.insert(s);
    while(!q.empty()){
        node t=q.front();
        if(t.s==" 123456789"){
            cout<<t.cnt;
            return 0;
        }
        q.pop();
        int x;
        for(int i=1;i<=9;i++){
            if(t.s[i]=='9'){
                x=i;
            }
        }
        for(int num:ed[x]){
            if(num!=t.last){
                string s0=t.s;
                swap(s0[x],s0[num]);
				if(has.count(s0)==0){
					q.push({s0,x,t.cnt+1});
					has.insert(s0);
				}
            }
        }
    }
    cout<<-1;
    return 0;
}
