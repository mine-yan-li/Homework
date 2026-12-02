/*#include <iostream>
using namespace std;

template <class T>
class ChainNode {

private:
    T data;
    ChainNode<T>* link;

    static ChainNode<T>* available;

public:

    // 建立節點
    ChainNode(const T& data) {
        this->data = data;
        link = 0;
    }

    // 取得節點
    static ChainNode<T>* GetNode(const T& data) {

        ChainNode<T>* p;

        if (available != 0) {

            cout << "使用舊節點" << endl;

            p = available;
            available = available->link;

            p->data = data;
            p->link = 0;

        }
        else {

            cout << "建立新節點" << endl;

            p = new ChainNode<T>(data);
        }

        return p;
    }

    // 歸還節點
    static void RetNode(ChainNode<T>* p) {

        cout << "歸還節點：" << p->data << endl;

        p->link = available;
        available = p;
    }

    // 清空所有可用節點
    static void ClearAvailable() {

        while (available != 0) {

            ChainNode<T>* p = available;

            cout << "釋放節點：" << p->data << endl;

            available = available->link;

            delete p;
        }

        cout << "Available Lists 已清空" << endl;
    }

    // 顯示目前節點的資料
    T GetData() {
        return data;
    }
    // 顯示目前可用節點
    static void DisplayAvailable() {

        ChainNode<T>* p = available;

        cout << "Available: ";

        while (p != 0) {
            cout << p->data << " -> ";
            p = p->link;
        }

        cout << "NULL" << endl;
    }
};

// 初始化 static 指標
template <class T>
ChainNode<T>* ChainNode<T>::available = 0;


int main() {

    // 第一次建立兩個節點
    ChainNode<int>* A = ChainNode<int>::GetNode(10);
    ChainNode<int>* B = ChainNode<int>::GetNode(20);

    cout << "\n第一次建立完成" << endl;
    cout << "A = " << A->GetData() << endl;
    cout << "B = " << B->GetData() << endl;

    // 把 A 放回可用串列
    cout << "\n歸還 A" << endl;
    ChainNode<int>::RetNode(A);

    ChainNode<int>::DisplayAvailable();

    // 再取得一個節點
    cout << "\n再次取得節點" << endl;
    ChainNode<int>* C = ChainNode<int>::GetNode(99);

    cout << "C = " << C->GetData() << endl;

    ChainNode<int>::DisplayAvailable();

    // 把 C 和 B 都放回可用串列
    cout << "\n歸還 C 和 B" << endl;
    ChainNode<int>::RetNode(C);
    ChainNode<int>::RetNode(B);

    ChainNode<int>::DisplayAvailable();

    // 釋放所有可用節點
    cout << "\n清空倉庫" << endl;
    ChainNode<int>::ClearAvailable();

    return 0;
}
*/
