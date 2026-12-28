//=====栈-表达式求值=====// 
string s;
stack<int> num;
stack<char> op;
void culi(){
	while(!op.empty()&&op.top()!='('){
		int a=num.top();num.pop();
		int b=num.top();num.pop();
		if(op.top()=='+') num.push(a+b);
		else if(op.top()=='-') num.push(b-a);
		else if(op.top()=='*') num.push(a*b);
		else num.push(b/a);
		op.pop();
	}
	if(!op.empty()&&op.top()=='(') op.pop();//弹出'(' 
}
int flg[200];//运算符优先级 
int main()
{
	//确定优先级
	flg['*']=2;flg['/']=2;
	flg['+']=1;flg['-']=1; 
	flg['(']=0;
	cin>>s;//输入表达式 
	for(int i=0;i<s.size();i++){
		if(isdigit(s[i])){//压入数字——直到当前字符不为数字 
			int sum=0;
			while(i<s.size()&&isdigit(s[i])){
				sum*=10;
				sum+=s[i]-'0';
				++i;
			}
			num.push(sum);
		}
		if(s[i]=='('){//隔离带 
			op.push(s[i]);
		}else if(s[i]==')'){//计算括号内的数 
			culi();
		}else if(s[i]=='+'||s[i]=='-'||s[i]=='*'||s[i]=='/'){//压入运算符 
			while(!op.empty()&&flg[op.top()]>=flg[s[i]]){//如果栈顶运算符优先级高则先计算 
				int a=num.top();num.pop();
				int b=num.top();num.pop();
				if(op.top()=='+') num.push(a+b);
				else if(op.top()=='-') num.push(b-a);
				else if(op.top()=='*') num.push(a*b);
				else num.push(b/a);
			    op.pop();
			}
			op.push(s[i]);
		}
	}
	culi();//计算栈中剩余的数 
	cout<<num.top();//输出结果 
	return 0;
}
