//=====栈-手写栈=====// 
int n;
int a[100009];
stack<int> s;
int main()
{
    ios::sync_with_stdio(false);  
    cin.tie(nullptr);
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
    }
    s.push(-1);
    //求左侧第一个比当前元素小的元素 
    for(int i=1;i<=n;i++){
        while(s.top()>=a[i]) s.pop();//左侧比当前点大的元素不能作为右侧元素的答案 
        cout<<s.top()<<" ";
        s.push(a[i]);
    }
    return 0;
}
