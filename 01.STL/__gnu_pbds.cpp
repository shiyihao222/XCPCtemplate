#include <iostream>
#include <ext/pb_ds/priority_queue.hpp>

using namespace std;
using namespace __gnu_pbds;

// 定义一个大根堆，元素类型为 long long，使用 pairing_heap_tag
typedef __gnu_pbds::priority_queue<
    long long,                          // 元素类型
    less<long long>,                    // 比较器（less 为大根堆，greater 为小根堆）
    pairing_heap_tag                    // 堆的实现策略
> PQueue;

int main() {
    PQueue pq1, pq2;
    
    pq1.push(10);
    pq1.push(20);
    pq2.push(5);
    pq2.push(15);
    
    // 合并：把 pq2 全部并入 pq1，合并后 pq2 为空
    pq1.join(pq2);  
    
    cout << pq1.top() << endl;  // 20
    cout << pq1.size() << endl; // 4
    cout << pq2.size() << endl; // 0（已被清空）
    
    pq1.pop();
    cout << pq1.top() << endl;  // 15
    
    return 0;
}
