# 41443116

## 一、解題說明

用Circular Linked List實作多項式ADT，完成多項式的輸入、輸出、複製、指定、相加、相減、相乘，以及代入數值計算。

用鏈結串列儲存每一項多項式。每個節點都會存放係數（Coefficient）、指數（Exponent），以及指向下一個節點的指標（Link）。

例如：

| 項目 | 係數（Coefficient） | 指數（Exponent） |
|---|---:|---:|
| `3x^3` | 3 | 3 |
| `2x^2` | 2 | 2 |
| `-5x` | -5 | 1 |
| `7` | 7 | 0 |

### 解題策略

本次實作主要分成以下幾個部分：

1. 使用 `ChainNode` 建立節點，儲存多項式每一項的資料。
2. 使用 `Chain` 管理整條 Circular Linked List，並建立 Header Node。
3. 使用 `ChainIterator` 走訪串列，取得目前節點的資料及移動位置。
4. 使用 `Available List` 回收已經刪除的節點，讓之後新增資料時可以重複使用。
5. 使用 `Term` 儲存多項式的係數與指數。
6. 使用 `Polynomial` 實作多項式的輸入、輸出、複製、指定及各種運算。

### Circular Linked List 的實作想法

這次最主要的部分是環狀鏈結串列。一般鏈結串列的最後一個節點會指向 `NULL`，但 Circular Linked List 的最後一個節點會指回 Header Node，形成一個環狀結構。

程式使用 `first` 指向 Header Node，使用 `last` 指向最後一個資料節點。

當串列為空時：

```cpp
first = new ChainNode<T>;
first->link = first;
last = first;
```

這樣 Header Node 就會指向自己，代表目前沒有任何資料。

走訪串列時，使用 `Begin()` 取得第一個資料節點，使用 `End()` 取得 Header Node 作為結束位置。當 Iterator 回到 Header Node 時，就代表走訪結束。

### Available List 的實作想法

這次作業另外使用 Available List 管理已經從主要串列刪除的節點。

一開始我把它想成一個節點倉庫。當刪除節點時，不會馬上使用 `delete` 釋放記憶體，而是先將節點放進 Available List。之後如果需要新增節點，就先檢查倉庫中是否有可以使用的節點。

主要使用以下兩個函式：

`RetNode()`：將已經刪除的節點放回 Available List。

`GetNode()`：需要新增節點時，優先從 Available List 取出節點重新使用；如果倉庫是空的，才使用 `new` 建立新節點。

最後使用 `ClearAvailable()` 將倉庫內剩下的節點真正釋放。

這種方式可以減少頻繁配置及釋放記憶體的次數，讓節點能夠重複利用。

### 多項式相加的發想過程

多項式相加的部分，我使用兩個 Iterator，分別走訪多項式 A 和多項式 B，再比較目前兩個節點的指數。

處理方式如下：

1. 如果兩個指數相同，就將係數相加，並將兩個 Iterator 都移動到下一個節點。
2. 如果 A 的指數較大，就先將 A 的項目放入結果。
3. 如果 B 的指數較大，就先將 B 的項目放入結果。
4. 如果其中一個多項式已經走訪完畢，就將另一個多項式剩下的項目全部加入結果。
5. 如果兩個係數相加後為 0，就不需要新增該項目。

這個方法使用兩個 Iterator 同時走訪，可以避免每次都重新搜尋整條串列。

不過，這個方法假設兩個輸入多項式都已經按照指數由大到小排列，因此輸入時需要特別注意順序。

### 多項式相減的想法

相減的邏輯與相加很接近，主要差別在於係數的計算方式。

處理方式如下：

1. 如果兩個指數相同，就使用 A 的係數減去 B 的係數。
2. 如果 A 的指數較大，就直接將 A 的項目加入結果。
3. 如果 B 的指數較大，就將 B 的係數改成負數後加入結果。
4. 如果其中一個多項式已經走訪完畢，就將剩下的項目加入結果。
5. 如果相減後係數為 0，就不新增該項目。

例如：

\[
A(x)=3x^3+2x^2-5x+7
\]

\[
B(x)=2x^3+4x-7
\]

相減後：

\[
A(x)-B(x)=x^3+2x^2-9x+14
\]

### 多項式相乘的想法

多項式相乘使用兩層 `while` 迴圈，讓 A 的每一項都與 B 的每一項相乘。

計算規則為：

- 係數相乘。
- 指數相加。
- 將乘積加入結果多項式。

例如：

\[
(2x+2)(2x^2+4x)
\]

展開後：

\[
4x^3+8x^2+4x^2+8x
\]

合併相同指數的項目後：

\[
4x^3+12x^2+8x
\]

這次使用 `AddTerm()` 處理新增項目。它會先尋找結果串列中是否有相同指數，如果有，就將係數累加；如果沒有，就依照指數由大到小插入新的節點。

如果合併後係數變成 0，就使用 `Erase()` 刪除該節點，並將節點放回 Available List。

### 多項式代入計算的想法

代入計算的方式比較直觀，就是將每一項的係數乘上指定數值的指數次方，再將所有結果加起來。

程式使用：

```cpp
answer = answer + p->coef * pow(x, p->exp);
```

例如：

\[
A(x)=3x^3+2x^2-5x+7
\]

當 \(x=2\) 時：

\[
A(2)=3(2^3)+2(2^2)-5(2)+7
\]

\[
=24+8-10+7
\]

\[
=29
\]

程式使用 `pow()` 計算指數次方，再將每一項的結果累加。

## 二、Algorithm Design & Programming
以下是完整程式:
```cpp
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

```
以下是本次程式的主要類別與函式：

| 類別或函式 | 功能 |
|---|---|
| `ChainNode` | 建立節點，儲存資料與下一個節點的位址 |
| `GetNode()` | 從 Available List 取得節點，或建立新節點 |
| `RetNode()` | 將刪除的節點放回 Available List |
| `ClearAvailable()` | 釋放 Available List 中的節點 |
| `ChainIterator` | 取得目前節點資料及移動到下一個節點 |
| `Chain` | 管理 Circular Linked List |
| `Begin()` | 取得第一個資料節點 |
| `End()` | 取得 Header Node，作為走訪結束位置 |
| `InsertBack()` | 在串列尾端新增節點 |
| `InsertBefore()` | 在指定節點前面新增節點 |
| `Erase()` | 刪除指定節點並回收 |
| `Clear()` | 清空串列中的資料節點 |
| `Term` | 儲存多項式的係數與指數 |
| `Polynomial` | 管理多項式及執行多項式運算 |
| `operator>>` | 輸入多項式 |
| `operator<<` | 輸出多項式 |
| `operator+` | 多項式相加 |
| `operator-` | 多項式相減 |
| `operator*` | 多項式相乘 |
| `Evaluate()` | 將指定數值代入多項式計算 |
| `AddTerm()` | 新增項目、合併相同指數並維持降冪排列 |

### 主要程式碼說明

**1. 建立環狀串列**

```cpp
Chain() {
    first = new ChainNode<T>;
    first->link = first;
    last = first;
}
```

建構子會先建立 Header Node，並讓 Header Node 指向自己。這代表串列目前是空的。`last` 也先指向 Header Node，等到新增資料時再更新。

**2. 取得或建立節點**

```cpp
static ChainNode<T>* GetNode(const T& data) {
    ChainNode<T>* p;

    if (available != 0) {
        p = available;
        available = available->link;
        p->data = data;
        p->link = 0;
    }
    else {
        p = new ChainNode<T>(data);
    }

    return p;
}
```

這個函式會先檢查 Available List 是否有可以使用的節點。如果有，就取出第一個節點並重新設定資料；如果沒有，才建立新的節點。

**3. 刪除並回收節點**

```cpp
static void RetNode(ChainNode<T>* p) {
    p->link = available;
    available = p;
}
```

這裡不會真正刪除節點，而是讓目前節點指向 Available List 原本的第一個節點，再讓 `available` 改為指向目前節點。

**4. 新增多項式項目**

```cpp
void InsertBack(const T& data) {
    ChainNode<T>* p = ChainNode<T>::GetNode(data);

    p->link = first;
    last->link = p;
    last = p;
}
```

先取得一個可以使用的節點，再讓新節點指回 Header Node，接著將原本最後一個節點連接到新節點，最後更新 `last`。

**5. 多項式相乘時合併相同指數**

```cpp
if (p != end && p->exp == exp) {
    p->coef = p->coef + coef;

    if (p->coef == 0) {
        poly.Erase(p);
    }
}
else {
    poly.InsertBefore(p, temp.Set(coef, exp));
}
```

這段是 `AddTerm()` 的核心。找到相同指數時，就將係數相加；如果相加後變成 0，就刪除該節點。如果沒有相同指數，就將新項目插入適當的位置，維持指數由大到小的順序。

完整程式碼放在本次作業的 `.cpp` 檔案中。

## 三、效能分析

令第一個多項式有 \(m\) 項，第二個多項式有 \(n\) 項。

| 函式 | 時間複雜度 | 額外空間複雜度 | 原因 |
|---|---|---|---|
| `GetNode()` | 平均 \(O(1)\) | \(O(1)\) | 有可用節點時直接取出，否則建立一個新節點 |
| `RetNode()` | \(O(1)\) | \(O(1)\) | 直接將節點放到 Available List 前端 |
| `InsertBack()` | \(O(1)\) | \(O(1)\) | 使用 `last` 指標直接在尾端新增 |
| `InsertBefore()` | \(O(n)\) | \(O(1)\) | 需要從 Header Node 開始尋找指定節點的前一個節點 |
| `Erase()` | \(O(n)\) | \(O(1)\) | 需要尋找欲刪除節點的前一個節點 |
| `Add()` | \(O(m+n)\) | \(O(m+n)\) | 使用兩個 Iterator 同時走訪並比較指數 |
| `Subtract()` | \(O(m+n)\) | \(O(m+n)\) | 與加法相同，依序比較兩個多項式的指數 |
| `Multiply()` | 最壞 \(O(m^2n^2)\) | \(O(mn)\) | 每一組乘積都會呼叫 `AddTerm()`，而 `AddTerm()` 可能需要線性搜尋及插入 |
| `Evaluate()` | \(O(m)\) | \(O(1)\) | 逐項計算並累加結果 |
| `operator<<` | \(O(m)\) | \(O(1)\) | 逐項輸出多項式 |

其中，`Add()` 和 `Subtract()` 的時間複雜度成立的前提是兩個輸入多項式都依照指數由大到小排列。

`Multiply()` 需要將 A 的每一項與 B 的每一項相乘，總共會產生最多 \(mn\) 組乘積。每次呼叫 `AddTerm()` 都可能需要搜尋目前結果串列，因此最壞情況下為 \(O(m^2n^2)\)。

本次使用 Available List 重複利用節點，可以減少頻繁配置與釋放記憶體的成本，但不代表所有操作的時間複雜度都會因此降低。

## 四、測試與驗證

### 測試一：正常多項式運算

第一個多項式 A：

```text
4
3 3
2 2
-5 1
7 0
```

第二個多項式 B：

```text
3
2 3
4 1
-7 0
```

代入值：

```text
2
```

代表：

\[
A(x)=3x^3+2x^2-5x+7
\]

\[
B(x)=2x^3+4x-7
\]

預期結果：

```text
A = 3x^3 + 2x^2 - 5x + 7
B = 2x^3 + 4x - 7

Copy of A = 3x^3 + 2x^2 - 5x + 7
Assigned copy of B = 2x^3 + 4x - 7

A + B = 5x^3 + 2x^2 - x
A - B = x^3 + 2x^2 - 9x + 14
A * B = 6x^6 + 4x^5 - 3x^4 + 12x^3 + 21x^2 + 63x - 49

A(2) = 29
```

這筆測試可以同時確認多項式輸入、輸出、複製建構子、指定運算子、加法、減法、乘法及代入計算。

### 測試二：相同指數合併

使用：

\[
A(x)=2x+2
\]

\[
B(x)=2x^2+4x
\]

預期相乘結果：

\[
A(x)B(x)=4x^3+12x^2+8x
\]

這個測試主要確認 `AddTerm()` 是否能正確找到相同指數，並將係數累加。

### 測試三：係數相加後變成零

使用：

\[
A(x)=3x^2+2x
\]

\[
B(x)=-3x^2+5
\]

相加結果：

\[
A(x)+B(x)=2x+5
\]

原本指數為 2 的兩項係數相加後變成 0，因此結果中不應該保留 \(x^2\) 項目。

這個測試可以確認 `operator+` 是否會略過係數為 0 的項目。

### 測試四：乘法合併後刪除零係數節點

使用：

\[
A(x)=x+1
\]

\[
B(x)=x-1
\]

相乘後：

\[
A(x)B(x)=x^2-1
\]

其中 \(x\) 項的係數相加後會變成 0。程式會透過 `Erase()` 刪除該節點，並使用 `RetNode()` 將它放回 Available List。

這個測試可以確認乘法合併、節點刪除及 Available List 回收是否正常。

### 測試五：零多項式

如果輸入的多項式沒有任何項目，輸出函式會透過：

```cpp
if (p == end) {
    os << 0;
    return os;
}
```

判斷串列是否為空。如果 Iterator 一開始就指向 Header Node，代表沒有資料，因此直接輸出 `0`。

### 測試限制

目前 `operator+` 和 `operator-` 使用兩個 Iterator 同時走訪，因此輸入資料必須依照指數由大到小排列。

另外，`operator>>` 目前只會排除係數為 0 的項目，並沒有自動排序或檢查指數順序。因此輸入時需要遵守程式的要求，否則加法與減法可能產生錯誤結果。

本次 `Term` 使用 `int` 儲存係數，因此目前只支援整數係數。

## 效能量測（Measuring）

### 測試資料

第一個多項式：

\[
3x^3+2x^2-5x+7
\]

第二個多項式：

\[
2x^3+4x-7
\]

代入值：

\[
x=2
\]

### 測試結果

| 測試項目 | 執行結果 |
|---|---|
| 多項式相加 | \(5x^3+2x^2-x\) |
| 多項式相減 | \(x^3+2x^2-9x+14\) |
| 多項式相乘 | \(6x^6+4x^5-3x^4+12x^3+21x^2+63x-49\) |
| 第一個多項式代入 \(x=2\) | 29 |
| 第二個多項式代入 \(x=2\) | 17 |
| 整體程式執行時間 | 54.5612 毫秒 |

## 六、心得討論

這次作業比上次使用動態陣列的多項式實作更困難，因為這次要使用 Circular Linked List，而且還要處理 Header Node、Iterator 和 Available List。

一開始看到 first、last、link 這些指標時，常常不知道它們到底指向哪裡。後來透過畫圖的方式，才慢慢理解每個節點之間的關係。尤其是 Circular Linked List 的最後一個節點不是指向 NULL，而是指回 Header Node，這個地方花了我不少時間理解。

這次我覺得最有挑戰性的部分是 Available List。一開始我不太理解為什麼刪除節點後不直接使用 delete，而是要先把節點放進另一個串列。為了弄懂這個概念，我另外建立了一個獨立的小程式，專門測試 GetNode()、RetNode() 和 ClearAvailable()。

在這個練習程式中，我先建立兩個節點 A 和 B，再將 A 歸還到 Available List，接著使用 GetNode() 取得一個新節點 C，並將資料改成 99。透過觀察輸出結果，我發現程式並沒有重新建立一個節點，而是直接拿回原本 A 使用過的節點，重新設定裡面的資料。

我也加入了 DisplayAvailable()，讓自己可以直接看到目前 Available List 裡面有哪些節點。最後再使用 ClearAvailable() 將倉庫中的節點真正釋放。透過這個小程式，我才真正理解 Available List 的用途，也更清楚知道 RetNode() 並不是刪除記憶體，而是先將節點保留下來，讓之後可以重複使用。

這次我覺得最有幫助的還有 ChainIterator。以前使用陣列時，通常都是透過索引 i 來取得資料，但鏈結串列沒有辦法直接使用索引，所以需要 Iterator 幫助我們走訪每個節點。透過 Begin() 和 End()，就可以使用 while 迴圈依序讀取資料，直到回到 Header Node 為止。

在多項式加法和減法的部分，我使用兩個 Iterator 同時走訪兩條串列，並比較目前的指數。這個方法和上次使用陣列的想法有些相似，但這次不再使用索引，而是透過 Iterator 移動到下一個節點。

乘法則是使用兩層 while 迴圈，讓兩個多項式的每一項互相相乘，再透過 AddTerm() 將相同指數的項目合併。這部分讓我更了解鏈結串列在新增、搜尋和刪除資料時的操作方式，

這次也重新複習了建構子、複製建構子、指定運算子及解構子。尤其是複製建構子和指定運算子，讓我理解到複製整條串列時，不能只複製原本節點的指標，而是需要建立新的節點，再將資料逐一複製過去，這樣兩個串列才不會共用同一批節點。

這次作業花了我不少時間，尤其是指標之間的連結關係和節點回收的部分。不過，透過這次實作以及另外撰寫 Available List 的練習程式，我對 Circular Linked List 的操作、Iterator 的使用，以及動態記憶體管理有了更深入的理解，也比之前更能看懂老師上課教的鏈結串列程式碼，這次在寫程式時很多也是從老師給的簡報還有上課內容去改的，讓我更能知道簡報內容了
