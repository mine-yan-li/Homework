#include <iostream>
#include <cmath>
using namespace std;

template <class T>  //chain是類別
class Chain;//管理整條串列鏈結

template <class T> //同上
class ChainIterator;//指向目前讀取的節點並移動到下個

template <class T>
class ChainNode { //建立串列節點 也是真正存放資料的節點
    friend class Chain<T>; //讓chain能動chainnode的private
    friend class ChainIterator<T>;//同上

private:
    T data; //儲存資料
    ChainNode<T>* link; //指向下個節點

    static ChainNode<T>* available; // 儲存已經刪除，可以重新利用的節點

public:
    ChainNode() { //建立空節點 考試有考
        link = 0;
    }

    ChainNode(const T& data) {
        this->data = data;//建立有資料的節點
        link = 0;
    }

    static ChainNode<T>* GetNode(const T& data) {
        ChainNode<T>* p;

        if (available != 0) { //檢查有沒有可以用的節點
            p = available;//把ava的位置複製給p 	先記住第一個可用節點的位置
            available = available->link;//找到ava指向的節點 讀取link 讓 available 移到下一個節點
            p->data = data;//把p指向的data資料改掉 把新資料放進剛才拿出來的節點
            p->link = 0;//讓p不再指向其他節點 清除這個節點原本的下一個連結
        }
        else {//沒有的話
            p = new ChainNode<T>(data); //建立新節點
        }

        return p;
    }

    static void RetNode(ChainNode<T>* p) {//回收節點等下次用
        p->link = available;//p指向的link為ava的第一節點
        available = p;//ava改指向為p
    }

    static void ClearAvailable() { //釋放ava所有節點
        while (available != 0) {
            ChainNode<T>* p = available; //記住第一個
            available = available->link;//ava移動到下個節點
            delete p;//刪掉
        }
    }
};

template <class T>
//ChainNode<T>*指向 ChainNode 節點的指標   ChainNode<T>::available：這變數屬於 ChainNode 類別
ChainNode<T>* ChainNode<T>::available = 0; //ava->NULL

template <class T>
class ChainIterator {//紀錄目前走到哪個節點的類別
    friend class Chain<T>;

private:
    ChainNode<T>* current;//current指標記住目前所在節點

public:
    ChainIterator() {
        current = 0;//建構子指向空
    }

    ChainIterator(ChainNode<T>* p) {
        current = p;//當傳入p時 current指向p
    }

    //ex:*it取得目前節點的資料  *it = 99：修改目前節點的資料
    T& operator*() const {//取得目前節點的資料
        return current->data;
    }

    //跟上面有差 位址與資料 ex:	it->coef
    T* operator->() const {//取得目前資料的位址
        return &current->data;
    }

    ChainIterator<T>& operator++() { //移動到下個節點 ex:++it A(10)->B(20) 讓current從a移到b
        current = current->link; //++it就等於這個
        return *this;//iterator物件本身
    }

    bool operator==(const ChainIterator<T>& x) const { //判斷兩個iterator是不是相同
        return current == x.current;
    }

    bool operator!=(const ChainIterator<T>& x) const { //不同的話
        return current != x.current;
    }
};

// Circular linked list with one header node.
template <class T>
class Chain {
    friend class ChainIterator<T>;

public:
    typedef ChainIterator<T> iterator; //縮短名稱

private:
    ChainNode<T>* first;  // header node
    ChainNode<T>* last;   // last data node

public:
    Chain() {
        first = new ChainNode<T>; //建立新節點 並讓first指向他 header
        first->link = first; //讓header指向自己 環狀
        last = first;//最後也是頭
    }

    Chain(const Chain<T>& x) { //copy ex:B(A) B就會copyA的資料 但節點是分開的 逐個複製資料
        first = new ChainNode<T>; //建立複製的自己的節點
        first->link = first;//同上
        last = first;

        ChainNode<T>* p = x.first->link;//first指向link裁示第一個資料節點 不然會是header
        while (p != x.first) {//一直複製資料直到p回到hearder
            InsertBack(p->data);//目前節點的資料複製到 B 的尾端
            p = p->link;//移動到下個節點
        }
    }

    Chain<T>& operator=(const Chain<T>& x) {//已經存在的物件重新指定資料
        if (this != &x) {//判斷自己指定給自己 ex:B=A this->B &x->A 繼續
            Clear();//清除原本節點資料

            ChainNode<T>* p = x.first->link; //同COPY
            while (p != x.first) {
                InsertBack(p->data);
                p = p->link;
            }
        }
        return *this;//回傳目前的 Chain 物件本身
    }

    ~Chain() {//解構
        Clear();
        delete first;
    }

    bool IsEmpty() const {
        return first->link == first; //沒資料的話HEADER會指向自己 first to first
    }

    iterator Begin() const {//exx iterator it=Begin() 那it會指向第一筆資料節點 *it能取得資料
        return iterator(first->link); //建立一個 Iterator，讓它指向第一個資料節點 
    }

    iterator End() const {
        return iterator(first);//取得結束位置 環狀 所以取first 也就是header
    }

    void Clear() {//清空串列 header->好多資料->header 變成 header->headeer
        ChainNode<T>* p = first->link;//讓p指向第一個資料節點 ex:A(10)

        while (p != first) {
            ChainNode<T>* q = p; //q記住p 要回收
            p = p->link; //p指向下個資料
            ChainNode<T>::RetNode(q); //放進available倉庫
        }

        first->link = first; //讓header指回自子
        last = first;//頭等於尾 環狀
    }

    void InsertBack(const T& data) {//在Circular Linked List的最後新增一個節點
        ChainNode<T>* p = ChainNode<T>::GetNode(data);//檢查倉庫AVA

        p->link = first;//讓最後節點指回HEADER 環狀
        last->link = p;
        last = p;//LAST改指向p
    }

    //我花了很多時間理解
    void InsertBefore(iterator pos, const T& data) {//指定節點前面插入
        ChainNode<T>* previous = first;//建立前一個節點讓它指向header

        while (previous->link != pos.current) {//pre指向header,pre->link指向A pos.cur指向b ,be like A!=B
            previous = previous->link;//往下個節點移動
        }

        ChainNode<T>* p = ChainNode<T>::GetNode(data);//取得新節點
        p->link = pos.current;//讓新節點指向pos
        previous->link = p;//讓pre指向新節點

        if (pos.current == first) {//環狀
            last = p;
        }
    }

    void Erase(iterator pos) {//刪除指定節點
        if (pos.current == first) {//避免刪除Header
            return;//不做任何事 不然會有bug
        }

        //找到要刪除節點的前一個節點
        ChainNode<T>* previous = first;//同上
        while (previous->link != pos.current) {
            previous = previous->link;
        }

        ChainNode<T>* p = pos.current;
        previous->link = p->link;

        if (p == last) {
            last = previous;
        }

        ChainNode<T>::RetNode(p);
    }
};

struct Term {
    int coef;//係數
    int exp;//指數

    Term Set(int c, int e) {
        coef = c;
        exp = e;
        return *this;//回傳term本身
    }
};

class Polynomial {
public:
    Polynomial() {//建構
    }

    Polynomial(const Polynomial& a) {//複製建構子 建立新多項式並複製a資料
        poly = a.poly;//使用operator=複製整條串列
    }

    Polynomial& operator=(const Polynomial& a) {//已存在的多項式重新指定資料
        if (this != &a) {//判斷是否自己給自己
            poly = a.poly;//複製
        }
        return *this;//回傳目前物件
    }

    ~Polynomial() {//解構
    }

    friend istream& operator>>(istream& is, Polynomial& x) {//輸入多項事
        int n;//紀錄多項式有幾個
        int c, e;//c係數 e指數

        x.poly.Clear();//清除原本資料
        is >> n;//讀取項目數量

        for (int i = 0; i < n; i++) {
            is >> c >> e;//輸入

            if (c != 0) {//係數不為0才存
                Term temp;
                temp.Set(c, e);
                x.poly.InsertBack(temp);
            }
        }

        return is;//回傳輸入
    }

    friend ostream& operator<<(ostream& os, const Polynomial& x) {//輸出多項式
        ChainIterator<Term> p = x.poly.Begin();//p指向第一個多項式項目
        ChainIterator<Term> end = x.poly.End();//取得串列結束位置(Header)
        bool firstTerm = true;//判斷是否為第一個項目

        if (p == end) {//直接到尾代表沒多項
            os << 0;
            return os;//結束輸出
        }

        while (p != end) {//沒有到header就繼續
            int c = p->coef;//目前係數
            int e = p->exp;//目前指數

            if (!firstTerm) {//處理正負
                if (c >= 0) os << " + ";
                else os << " - ";
            }
            else if (c < 0) {
                os << "-";
            }

            int value = c;//複製係數
            if (value < 0) value = -value;//負轉正

            if (e == 0 || value != 1) {//常數向輸出係數
                os << value;
            }

            if (e > 0) {//大於0才要加x
                os << "x";
                if (e > 1) {//大於1才要加^
                    os << "^" << e;
                }
            }

            firstTerm = false;//第一項輸出 後面處理正負
            ++p;//一道下一個
        }

        return os;
    }

    Polynomial operator+(const Polynomial& b) const {//多項式相加
        Term temp;//站存
        ChainIterator<Term> aHere = poly.Begin();//指向a第一項
        ChainIterator<Term> bHere = b.poly.Begin();//b第一項
        ChainIterator<Term> aEnd = poly.End();//a尾
        ChainIterator<Term> bEnd = b.poly.End();//b尾
        Polynomial c;//放相加結果

        while (aHere != aEnd && bHere != bEnd) {//都還有資料時繼續比較
            if (aHere->exp == bHere->exp) {//指數相同 係數相加
                int sum = aHere->coef + bHere->coef;//相加
                if (sum != 0) {
                    c.poly.InsertBack(temp.Set(sum, aHere->exp));//不為0才進c
                }
                ++aHere;//移動
                ++bHere;
            }
            else if (aHere->exp < bHere->exp) {//b指數較大 先放進c
                c.poly.InsertBack(temp.Set(bHere->coef, bHere->exp));
                ++bHere;
            }
            else {//同上 變a
                c.poly.InsertBack(temp.Set(aHere->coef, aHere->exp));
                ++aHere;
            }
        }

        while (aHere != aEnd) {//a還有資料就繼續放
            c.poly.InsertBack(temp.Set(aHere->coef, aHere->exp));
            ++aHere;
        }

        while (bHere != bEnd) {//同上
            c.poly.InsertBack(temp.Set(bHere->coef, bHere->exp));
            ++bHere;
        }

        return c;//回傳相加
    }

    Polynomial operator-(const Polynomial& b) const {//多項式相減 跟相加差不多
        Term temp;
        ChainIterator<Term> aHere = poly.Begin();
        ChainIterator<Term> bHere = b.poly.Begin();
        ChainIterator<Term> aEnd = poly.End();
        ChainIterator<Term> bEnd = b.poly.End();
        Polynomial c;

        while (aHere != aEnd && bHere != bEnd) {
            if (aHere->exp == bHere->exp) {
                int difference = aHere->coef - bHere->coef;
                if (difference != 0) {
                    c.poly.InsertBack(temp.Set(difference, aHere->exp));
                }
                ++aHere;
                ++bHere;
            }
            else if (aHere->exp < bHere->exp) {
                c.poly.InsertBack(temp.Set(-bHere->coef, bHere->exp));//算A-B 沒有匹配的直接改負數
                ++bHere;
            }
            else {
                c.poly.InsertBack(temp.Set(aHere->coef, aHere->exp));
                ++aHere;
            }
        }

        while (aHere != aEnd) {
            c.poly.InsertBack(temp.Set(aHere->coef, aHere->exp));
            ++aHere;
        }

        while (bHere != bEnd) {
            c.poly.InsertBack(temp.Set(-bHere->coef, bHere->exp));
            ++bHere;
        }

        return c;
    }

    Polynomial operator*(const Polynomial& b) const {//多項式相乘
        Polynomial c;//相乘結果
        ChainIterator<Term> aHere = poly.Begin();//A第一
        ChainIterator<Term> aEnd = poly.End();//A尾

        while (aHere != aEnd) {//取出A每一項
            ChainIterator<Term> bHere = b.poly.Begin();//B第一
            ChainIterator<Term> bEnd = b.poly.End();//B尾

            while (bHere != bEnd) {//讓AB相乘每項
                int newCoef = aHere->coef * bHere->coef;//站存係數
                int newExp = aHere->exp + bHere->exp;//站存指數
                c.AddTerm(newCoef, newExp);//相乘丟進C
                ++bHere;
            }

            ++aHere;
        }

        return c;
    }

    float Evaluate(float x) const {//代X算數字
        float answer = 0;
        ChainIterator<Term> p = poly.Begin();
        ChainIterator<Term> end = poly.End();

        while (p != end) {
            answer = answer + p->coef * pow(x, p->exp);//很直觀
            ++p;
        }

        return answer;
    }

private:
    Chain<Term> poly;//存取環狀每筆資料

    void AddTerm(int coef, int exp) {//新增項目 合併相同指數
        ChainIterator<Term> p = poly.Begin();//第一個開找
        ChainIterator<Term> end = poly.End();//取尾巴
        Term temp;//站存

        if (coef == 0) {//係數為0不新增
            return;
        }

        while (p != end && p->exp > exp) {//大到小插入
            ++p;
        }

        if (p != end && p->exp == exp) {//相同就相加
            p->coef = p->coef + coef;

            if (p->coef == 0) {//合併為0
                poly.Erase(p);//刪除 把節點丟到倉庫
            }
        }
        else {//沒找到相同指數
            poly.InsertBefore(p, temp.Set(coef, exp));//讓指數由大到小排序
        }
    }
};

int main() {
    {
        Polynomial a, b;
        float x;

        cout << "輸入A有幾個項目，接著輸入係數與指數";
        cin >> a;

        cout << "輸入B有幾個項目，接著輸入係數與指數";
        cin >> b;

        cout << "\nA = " << a << endl;
        cout << "B = " << b << endl;

        Polynomial copyA(a);
        cout << "Copy of A = " << copyA << endl;

        Polynomial copyB;
        copyB = b;
        cout << "Assigned copy of B = " << copyB << endl;

        cout << "A + B = " << a + b << endl;
        cout << "A - B = " << a - b << endl;
        cout << "A * B = " << a * b << endl;

        cout << "\nEnter x to evaluate A(x): ";
        cin >> x;
        cout << "A(" << x << ") = " << a.Evaluate(x) << endl;
    }

    ChainNode<Term>::ClearAvailable();

    return 0;
}
