
# 41443116

## 一、解題說明

使用 Linked List 實作 Sparse Matrix（稀疏矩陣），完成矩陣的輸入、輸出、複製、指定、相加、相減、相乘以及轉置運算。

本次作業主要使用 `MatrixNode` 建立矩陣節點，再使用 `Matrix` 管理整條 Linked List。每個節點儲存矩陣中非零元素的列、行、數值，以及指向下一個節點的指標。

由於稀疏矩陣中通常有大量元素為 0，因此不需要將所有元素都儲存在記憶體中，只需要儲存非零元素，便可以減少不必要的節點配置。

例如：

$$
A=
\begin{bmatrix}
1&0&0\\
0&3&0\\
0&0&5
\end{bmatrix}
$$

一般矩陣需要儲存 9 個元素，但 Sparse Matrix 只需要儲存以下 3 個非零元素：

| Row | Col | Value |
|---:|---:|---:|
| 0 | 0 | 1 |
| 1 | 1 | 3 |
| 2 | 2 | 5 |

### 解題策略

本次實作主要分成以下幾個部分：

1. 使用 `MatrixNode` 建立節點，儲存矩陣元素的 `row`、`col`、`value` 及 `next`。
2. 使用 `Matrix` 管理整條 Linked List，並記錄矩陣的列數與行數。
3. 使用 `Insert()` 新增非零元素，並維持節點依照座標排序。
4. 使用 `Get()` 尋找指定座標的元素，如果不存在則回傳 0。
5. 使用運算子多載實作矩陣的輸入、輸出、加法、減法及乘法。
6. 使用 `Transpose()` 交換矩陣元素的列與行。
7. 使用 Copy Constructor、Assignment Operator 及 Destructor 管理動態記憶體。
8. 使用選單讓使用者自行選擇矩陣運算及轉置對象。

### Sparse Matrix 的實作想法

這次主要使用單向 Linked List 儲存矩陣中的非零元素。

一般矩陣會直接使用二維陣列儲存所有元素，但如果矩陣中有大量的 0，就會浪費部分儲存空間。因此本次改成使用節點記錄非零元素的位置及數值。

每個節點包含：

- `row`：元素所在的列。
- `col`：元素所在的行。
- `value`：元素的數值。
- `next`：指向下一個節點。

例如：

$$
A=
\begin{bmatrix}
1&0&2\\
0&3&0
\end{bmatrix}
$$

在 Linked List 中可以表示為：

```text
first
  |
  v
[0,0,1] -> [0,2,2] -> [1,1,3] -> NULL
```

其中：

```text
[row,col,value]
```

代表每個節點儲存的矩陣資料。

本次使用 `first` 指向第一個非零元素，最後一個節點的 `next` 指向 `0`，代表串列結束。

當矩陣沒有任何非零元素時：

```cpp
first = 0;
```

這樣就可以表示一個所有元素皆為 0 的矩陣。

### 節點排序的實作想法

為了方便尋找矩陣元素，本次將節點依照 `row` 由小到大排列。

如果 `row` 相同，再依照 `col` 由小到大排列。

例如：

```text
[0,0,1] -> [0,2,2] -> [1,1,3]
```

而不是：

```text
[1,1,3] -> [0,0,1] -> [0,2,2]
```

維持排序有兩個好處：

1. `Get()` 尋找元素時，如果目前座標已經超過目標座標，就可以提前結束搜尋。
2. 輸出完整矩陣時，可以依照座標順序走訪節點，不需要每次都從串列開頭重新尋找。

### 矩陣轉置的實作想法

矩陣轉置（Transpose）是將原本的列與行互換。

假設原本元素位於：

$$
(row,col)
$$

轉置後會變成：

$$
(col,row)
$$

例如：

$$
A=
\begin{bmatrix}
1&0&2\\
0&3&0
\end{bmatrix}
$$

原本矩陣大小為：

$$
2\times3
$$

轉置後：

$$
A^T=
\begin{bmatrix}
1&0\\
0&3\\
2&0
\end{bmatrix}
$$

矩陣大小變成：

$$
3\times2
$$

Linked List 中原本的節點：

```text
[0,0,1] -> [0,2,2] -> [1,1,3]
```

交換座標後，經過 `Insert()` 排序，可以得到：

```text
[0,0,1] -> [1,1,3] -> [2,0,2]
```

本次轉置時不需要處理沒有儲存的零元素，只需要走訪原本的非零節點，將 `row` 與 `col` 交換，再插入新的矩陣即可。

另外，使用者可以自行選擇轉置 A 或 B，轉置完成後會將結果指定回原本的矩陣，使後續運算能夠使用更新後的矩陣。

---

## 二、程式實作

### 使用的標頭檔

本次程式只使用：

```cpp
#include <iostream>
using namespace std;
```

其中：

- `iostream`：負責矩陣及選單的輸入與輸出。
- `namespace std`：讓程式可以直接使用 `cout`、`cin`、`endl`、`istream` 及 `ostream`。

本次使用 `double` 儲存矩陣元素，因此可以輸入整數、負數及小數。

### 前置宣告

```cpp
class Matrix;
```

由於 `MatrixNode` 中的友元函式會先使用 `Matrix`，但此時 `Matrix` 類別尚未完整定義，因此需要先進行前置宣告，讓編譯器知道後面會建立這個類別。

### MatrixNode

```cpp
class MatrixNode {
    friend class Matrix;
    friend istream& operator>>(istream& is, Matrix& m);
    friend ostream& operator<<(ostream& os, const Matrix& m);

private:
    int row;
    int col;
    double value;
    MatrixNode* next;

public:
    MatrixNode(int row, int col, double value) {
        this->row = row;
        this->col = col;
        this->value = value;
        next = 0;
    }
};
```

`MatrixNode` 負責儲存矩陣中單一非零元素的資料。

| 成員 | 功能 |
|---|---|
| `row` | 記錄元素所在的列 |
| `col` | 記錄元素所在的行 |
| `value` | 記錄元素數值 |
| `next` | 指向下一個節點 |

建構子會根據傳入的 `row`、`col` 及 `value` 初始化節點，並先將 `next` 設為 `0`。

### Matrix

```cpp
class Matrix {
    friend istream& operator>>(istream& is, Matrix& m);
    friend ostream& operator<<(ostream& os, const Matrix& m);

private:
    int rows;
    int cols;
    MatrixNode* first;
};
```

`Matrix` 負責管理整個矩陣及 Linked List。

| 成員 | 功能 |
|---|---|
| `rows` | 矩陣列數 |
| `cols` | 矩陣行數 |
| `first` | 指向第一個非零元素 |

矩陣的實際尺寸與非零元素數量不一定相同。

例如一個 `10 × 10` 的矩陣共有 100 個位置，但如果只有 5 個非零元素，Linked List 中就只需要建立 5 個節點。

---

### 主要程式碼說明

**1. 建立矩陣**

```cpp
Matrix(int rows = 0, int cols = 0) {
    this->rows = rows;
    this->cols = cols;
    first = 0;
}
```

建構子負責設定矩陣大小，並將 `first` 設為 `0`。

此時雖然矩陣可能已經具有列數與行數，但尚未建立任何非零元素節點。

例如：

```cpp
Matrix A(3, 4);
```

代表建立一個 `3 × 4` 的矩陣。

此時：

```text
rows = 3
cols = 4
first = NULL
```

代表這個矩陣目前所有元素皆為 0。

---

**2. 新增或更新矩陣元素**

```cpp
void Insert(int row, int col, double value) {
    if (row < 0 || row >= rows || col < 0 || col >= cols) {
        return;
    }

    MatrixNode* current = first;
    MatrixNode* previous = 0;

    while (current != 0 &&
        (current->row < row ||
            (current->row == row && current->col < col))) {
        previous = current;
        current = current->next;
    }

    if (current != 0 &&
        current->row == row && current->col == col) {

        if (value == 0) {
            if (previous == 0) {
                first = current->next;
            }
            else {
                previous->next = current->next;
            }

            delete current;
        }
        else {
            current->value = value;
        }

        return;
    }

    if (value == 0) {
        return;
    }

    MatrixNode* newNode = new MatrixNode(row, col, value);

    if (previous == 0) {
        newNode->next = first;
        first = newNode;
    }
    else {
        newNode->next = current;
        previous->next = newNode;
    }
}
```

`Insert()` 是本次作業中重要的函式，負責新增、更新及刪除矩陣元素。

一開始先檢查座標是否超出矩陣範圍：

```cpp
if (row < 0 || row >= rows || col < 0 || col >= cols) {
    return;
}
```

如果座標不合法，就不進行任何操作。

接著建立兩個指標：

```cpp
MatrixNode* current = first;
MatrixNode* previous = 0;
```

其中：

- `current`：目前正在檢查的節點。
- `previous`：目前節點的前一個節點。

接著利用迴圈尋找適當的插入位置：

```cpp
while (current != 0 &&
    (current->row < row ||
        (current->row == row && current->col < col))) {
    previous = current;
    current = current->next;
}
```

當目前節點的 `row` 比新元素小時，就繼續往後尋找。

如果 `row` 相同，則比較 `col`。

例如原本串列為：

```text
[0,0,1] -> [1,1,3]
```

現在要插入：

```text
[0,2,2]
```

程式會先找到適當位置，再將節點插入中間：

```text
[0,0,1] -> [0,2,2] -> [1,1,3]
```

如果找到相同座標：

```cpp
if (current != 0 &&
    current->row == row && current->col == col)
```

代表該位置已經有元素。

此時分成兩種情況：

- 新數值不為 0：更新原本節點的 `value`。
- 新數值為 0：刪除原本節點，因為 Sparse Matrix 不需要儲存零元素。

刪除節點時：

```cpp
previous->next = current->next;
delete current;
```

先將前一個節點連接到下一個節點，再釋放目前節點的記憶體。

如果刪除的是第一個節點，則需要更新：

```cpp
first = current->next;
```

最後，如果目前座標不存在，而且新數值不為 0，就建立新節點並插入串列。

透過這樣的方式，可以維持節點排序，也可以避免儲存不必要的零元素。

---

**3. 取得指定座標的元素**

```cpp
double Get(int row, int col) const {
    MatrixNode* current = first;

    while (current != 0) {
        if (current->row == row && current->col == col) {
            return current->value;
        }

        if (current->row > row ||
            (current->row == row && current->col > col)) {
            return 0;
        }

        current = current->next;
    }

    return 0;
}
```

`Get()` 負責取得矩陣指定位置的數值。

例如：

```cpp
Get(1, 2);
```

代表取得第 1 列、第 2 行的元素。

如果找到相同座標，就直接回傳：

```cpp
return current->value;
```

由於節點已經依照座標排序，因此當目前節點的位置超過欲尋找的座標時：

```cpp
if (current->row > row ||
    (current->row == row && current->col > col)) {
    return 0;
}
```

就可以提前結束搜尋。

如果走訪完整條串列仍然找不到，代表該位置沒有儲存非零元素，因此回傳 0。

這個設計讓矩陣運算可以使用一般矩陣的座標方式進行計算，而不需要另外判斷該位置是否存在節點。

---

**4. 計算非零元素數量**

```cpp
int GetTerms() const {
    int count = 0;
    MatrixNode* current = first;

    while (current != 0) {
        count++;
        current = current->next;
    }

    return count;
}
```

這個函式負責計算目前矩陣有多少個非零元素。

每走訪一個節點就將 `count` 加 1。

例如：

```text
first -> [0,0,1] -> [0,2,2] -> [1,1,3] -> NULL
```

總共有 3 個節點，因此：

```text
Nonzero terms: 3
```

如果 `first` 為 `0`，代表沒有任何非零元素，函式就會回傳 0。

---

**5. 矩陣相加**

```cpp
Matrix operator+(const Matrix& b) const {
    Matrix result(rows, cols);

    if (rows != b.rows || cols != b.cols) {
        cout << "Error: Matrix size is different!" << endl;
        return result;
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            double value = Get(i, j) + b.Get(i, j);
            result.Insert(i, j, value);
        }
    }

    return result;
}
```

矩陣加法的條件是兩個矩陣的列數與行數必須相同。

假設：

$$
A=
\begin{bmatrix}
1&0\\
2&3
\end{bmatrix}
$$

$$
B=
\begin{bmatrix}
0&4\\
5&0
\end{bmatrix}
$$

相加後：

$$
A+B=
\begin{bmatrix}
1&4\\
7&3
\end{bmatrix}
$$

矩陣加法的計算方式為：

$$
C_{ij}=A_{ij}+B_{ij}
$$

程式使用兩層 `for` 迴圈走訪矩陣的每個座標。

```cpp
double value = Get(i, j) + b.Get(i, j);
```

分別取得 A、B 在相同位置的數值並相加。

最後呼叫：

```cpp
result.Insert(i, j, value);
```

將計算結果插入新矩陣。

如果相加結果為 0，`Insert()` 會自動略過，因此不會產生零元素節點。

---

**6. 矩陣相減**

```cpp
Matrix operator-(const Matrix& b) const {
    Matrix result(rows, cols);

    if (rows != b.rows || cols != b.cols) {
        cout << "Error: Matrix size is different!" << endl;
        return result;
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            double value = Get(i, j) - b.Get(i, j);
            result.Insert(i, j, value);
        }
    }

    return result;
}
```

矩陣減法與加法的邏輯相似，同樣需要兩個矩陣具有相同的尺寸。

矩陣減法公式：

$$
C_{ij}=A_{ij}-B_{ij}
$$

例如：

$$
A=
\begin{bmatrix}
1&0\\
2&3
\end{bmatrix}
$$

$$
B=
\begin{bmatrix}
0&4\\
5&0
\end{bmatrix}
$$

相減後：

$$
A-B=
\begin{bmatrix}
1&-4\\
-3&3
\end{bmatrix}
$$

程式只需要將加法中的 `+` 改成 `-`，即可完成矩陣減法。

如果相同位置的元素相減後為 0，也不會儲存在結果矩陣中。

---

**7. 矩陣相乘**

```cpp
Matrix operator*(const Matrix& b) const {
    Matrix result(rows, b.cols);

    if (cols != b.rows) {
        cout << "Error: Cannot multiply matrices!" << endl;
        return result;
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < b.cols; j++) {
            double sum = 0;

            for (int k = 0; k < cols; k++) {
                sum += Get(i, k) * b.Get(k, j);
            }

            result.Insert(i, j, sum);
        }
    }

    return result;
}
```

矩陣乘法與加法、減法不同，不是將相同位置的元素直接相乘。

矩陣乘法必須符合：

$$
A.cols=B.rows
$$

也就是 A 的行數必須等於 B 的列數。

假設：

$$
A_{m\times n}
$$

$$
B_{n\times p}
$$

相乘後會得到：

$$
C_{m\times p}
$$

所以程式建立結果矩陣時使用：

```cpp
Matrix result(rows, b.cols);
```

矩陣乘法公式：

$$
C_{ij}=\sum_{k=0}^{n-1}A_{ik}B_{kj}
$$

程式中使用三層迴圈：

- `i`：目前計算結果矩陣的列。
- `j`：目前計算結果矩陣的行。
- `k`：走訪 A 的第 `i` 列與 B 的第 `j` 行。

```cpp
sum += Get(i, k) * b.Get(k, j);
```

每次將對應元素的乘積累加到 `sum`。

例如：

$$
A=
\begin{bmatrix}
1&0\\
2&3
\end{bmatrix}
$$

$$
B=
\begin{bmatrix}
0&4\\
5&0
\end{bmatrix}
$$

計算第一列第一行：

$$
1\times0+0\times5=0
$$

計算第一列第二行：

$$
1\times4+0\times0=4
$$

計算第二列第一行：

$$
2\times0+3\times5=15
$$

計算第二列第二行：

$$
2\times4+3\times0=8
$$

因此：

$$
AB=
\begin{bmatrix}
0&4\\
15&8
\end{bmatrix}
$$

由於左上角的結果為 0，因此 Sparse Matrix 不會建立該位置的節點。

---

**8. 矩陣轉置**

```cpp
Matrix Transpose() const {
    Matrix result(cols, rows);
    MatrixNode* current = first;

    while (current != 0) {
        result.Insert(
            current->col,
            current->row,
            current->value
        );

        current = current->next;
    }

    return result;
}
```

`Transpose()` 負責將矩陣的列與行互換。

一開始先建立新的矩陣：

```cpp
Matrix result(cols, rows);
```

原本矩陣大小為：

$$
rows\times cols
$$

轉置後變成：

$$
cols\times rows
$$

接著從第一個非零元素開始走訪：

```cpp
MatrixNode* current = first;
```

在走訪過程中，將原本的 `row` 與 `col` 交換：

```cpp
result.Insert(
    current->col,
    current->row,
    current->value
);
```

例如原本節點：

```text
[0,2,5]
```

代表第 0 列、第 2 行的元素為 5。

轉置後變成：

```text
[2,0,5]
```

代表第 2 列、第 0 行的元素為 5。

其中 `value` 不需要改變，只需要交換座標。

最後回傳新的矩陣：

```cpp
return result;
```

這個函式本身不會直接修改原本的矩陣，而是建立一個新的轉置矩陣。

---

**9. 選擇轉置 A 或 B**

```cpp
case 4: {
    int select;

    cout << "\n1. Transpose A" << endl;
    cout << "2. Transpose B" << endl;
    cout << "Choose: ";
    cin >> select;

    if (select == 1) {
        A = A.Transpose();
        cout << "\nTranspose A:" << endl;
        Display(A);
    }
    else if (select == 2) {
        B = B.Transpose();
        cout << "\nTranspose B:" << endl;
        Display(B);
    }
    else {
        cout << "Invalid Choice!" << endl;
    }

    break;
}
```

原本的轉置功能會同時顯示 A 與 B 的轉置結果。

修改後加入選單，讓使用者可以自行選擇：

```text
1. Transpose A
2. Transpose B
```

如果輸入 1，就執行：

```cpp
A = A.Transpose();
```

如果輸入 2，就執行：

```cpp
B = B.Transpose();
```

這裡與單純使用：

```cpp
Display(A.Transpose());
```

不同。

單純使用 `Display(A.Transpose())` 只會顯示暫時建立的轉置矩陣，原本的 A 不會改變。

而：

```cpp
A = A.Transpose();
```

會將轉置結果指定回 A。

程式會先完成 `A.Transpose()`，建立新的矩陣，再透過指定運算子將資料複製回 A。

這樣做之後，使用者回到主選單選擇加法、減法、乘法或顯示矩陣時，都會使用更新後的矩陣。

如果對同一個矩陣連續轉置兩次：

$$
(A^T)^T=A
$$

就會回到原本的矩陣。

---

**10. 深層複製**

```cpp
void Copy(const Matrix& m) {
    rows = m.rows;
    cols = m.cols;
    first = 0;

    MatrixNode* current = m.first;
    MatrixNode* last = 0;

    while (current != 0) {
        MatrixNode* newNode = new MatrixNode(
            current->row,
            current->col,
            current->value
        );

        if (first == 0) {
            first = newNode;
        }
        else {
            last->next = newNode;
        }

        last = newNode;
        current = current->next;
    }
}
```

由於本次使用指標及動態記憶體儲存矩陣元素，因此不能只直接複製 `first` 的位址。

如果只複製指標：

```cpp
first = m.first;
```

就會造成兩個矩陣指向相同的 Linked List。

此時修改其中一個矩陣，可能會影響另一個矩陣，而且物件結束時也可能發生重複釋放記憶體的問題。

因此本次使用深層複製（Deep Copy）。

深層複製會逐一走訪原本矩陣的節點，並重新建立新的節點：

```cpp
MatrixNode* newNode = new MatrixNode(
    current->row,
    current->col,
    current->value
);
```

雖然兩個矩陣儲存的資料相同，但實際節點的記憶體位置不同。

複製建構子：

```cpp
Matrix(const Matrix& m) {
    Copy(m);
}
```

當使用已有的矩陣建立另一個矩陣時，就會呼叫 `Copy()`。

指定運算子：

```cpp
Matrix& operator=(const Matrix& m) {
    if (this != &m) {
        Clear();
        Copy(m);
    }

    return *this;
}
```

其中：

```cpp
if (this != &m)
```

是為了防止物件自己指定給自己。

如果是不同的矩陣，會先使用：

```cpp
Clear();
```

釋放原本的節點，再使用：

```cpp
Copy(m);
```

複製新的資料。

這個功能也是本次轉置後能夠儲存回原矩陣的重要原因。

---

**11. 釋放動態記憶體**

```cpp
void Clear() {
    MatrixNode* current = first;

    while (current != 0) {
        MatrixNode* temp = current;
        current = current->next;
        delete temp;
    }

    first = 0;
}
```

`Clear()` 負責釋放目前矩陣所有的節點。

由於本次使用 `new` 建立節點，因此使用完成後必須搭配 `delete` 釋放記憶體。

不能直接先刪除目前節點，再取得下一個節點：

```cpp
delete current;
current = current->next;
```

因為節點被刪除後，就不能再透過該節點取得下一個位置。

因此本次先使用暫時指標保存目前節點：

```cpp
MatrixNode* temp = current;
```

再移動 `current`：

```cpp
current = current->next;
```

最後才刪除：

```cpp
delete temp;
```

當所有節點都被釋放後，再將 `first` 設為 `0`。

Destructor：

```cpp
~Matrix() {
    Clear();
}
```

當矩陣物件生命週期結束時，就會自動呼叫 `Clear()`，避免動態配置的節點沒有被釋放。

---

**12. 矩陣輸入**

```cpp
istream& operator>>(istream& is, Matrix& m) {
    int rows, cols;

    cout << "Enter rows and columns: ";
    is >> rows >> cols;

    if (!is || rows <= 0 || cols <= 0) {
        cout << "Error: Invalid matrix size!" << endl;
        is.setstate(ios::failbit);
        return is;
    }

    Matrix temp(rows, cols);

    cout << "Enter matrix:" << endl;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            double value;
            is >> value;

            if (!is) {
                return is;
            }

            temp.Insert(i, j, value);
        }
    }

    m = temp;
    return is;
}
```

本次使用運算子多載實作矩陣輸入，因此可以直接使用：

```cpp
cin >> A;
cin >> B;
```

一開始先輸入矩陣的列數與行數：

```cpp
is >> rows >> cols;
```

如果輸入失敗，或是矩陣尺寸小於等於 0，就顯示錯誤訊息並結束此次輸入。

接著建立暫時矩陣：

```cpp
Matrix temp(rows, cols);
```

使用兩層迴圈依序讀取矩陣元素。

每讀取一個元素，就呼叫：

```cpp
temp.Insert(i, j, value);
```

如果輸入為 0，`Insert()` 會自動略過。

如果輸入為非零元素，才會建立節點。

例如輸入：

```text
2 3
1 0 2
0 3 0
```

代表：

$$
A=
\begin{bmatrix}
1&0&2\\
0&3&0
\end{bmatrix}
$$

實際儲存結果為：

```text
[0,0,1] -> [0,2,2] -> [1,1,3]
```

最後確認所有元素輸入成功後，才將暫時矩陣指定給原本的矩陣：

```cpp
m = temp;
```

這樣可以避免矩陣尚未完整輸入，就更新原本的資料。

---

**13. 矩陣輸出**

```cpp
ostream& operator<<(ostream& os, const Matrix& m) {
    MatrixNode* current = m.first;

    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            if (current != 0 &&
                current->row == i && current->col == j) {
                os << current->value << "\t";
                current = current->next;
            }
            else {
                os << 0 << "\t";
            }
        }

        os << endl;
    }

    return os;
}
```

本次同樣使用運算子多載實作矩陣輸出，因此可以直接使用：

```cpp
cout << A;
```

由於 Linked List 中只儲存非零元素，但使用者仍然需要看到完整矩陣，因此輸出時需要將沒有儲存的元素補回 0。

程式使用兩層迴圈走訪矩陣的每個座標。

如果目前節點的座標與正在輸出的位置相同：

```cpp
if (current != 0 &&
    current->row == i && current->col == j)
```

就輸出該節點的數值。

接著將 `current` 移動到下一個節點。

如果座標不同，就代表目前位置沒有儲存非零元素，因此輸出：

```cpp
os << 0 << "\t";
```

例如 Linked List：

```text
[0,0,1] -> [0,2,2] -> [1,1,3]
```

輸出時會還原為：

```text
1  0  2
0  3  0
```

由於節點已經排序，所以輸出過程中只需要依序移動 `current`，不需要在每個座標重新從 `first` 搜尋。

---

**14. 顯示 Sparse Matrix**

```cpp
void SparseDisplay() const {
    cout << "Sparse Matrix: " << rows << " x " << cols << endl;
    cout << "Nonzero terms: " << GetTerms() << endl;
    cout << "Row\tCol\tValue" << endl;

    MatrixNode* current = first;

    while (current != 0) {
        cout << current->row << "\t"
            << current->col << "\t"
            << current->value << endl;

        current = current->next;
    }
}
```

除了顯示完整矩陣外，本次也提供 Sparse Matrix 的表示方式。

`SparseDisplay()` 會先顯示：

- 矩陣大小。
- 非零元素數量。
- 每個非零元素的 `row`、`col`、`value`。

例如：

```text
Sparse Matrix: 2 x 3
Nonzero terms: 3
Row     Col     Value
0       0       1
0       2       2
1       1       3
```

這樣可以同時觀察完整矩陣與實際儲存的非零元素，確認程式是否真的有略過零元素。

`Display()` 則將兩種顯示方式整合在一起：

```cpp
void Display(const Matrix& m) {
    cout << "\nMatrix View:" << endl;
    cout << m << endl;

    cout << "Sparse View:" << endl;
    m.SparseDisplay();

    cout << endl;
}
```

因此不論是加法、減法、乘法或轉置，都可以直接呼叫 `Display()` 顯示結果。

---

### 程式功能整理

| 函式 | 功能 |
|---|---|
| `MatrixNode()` | 建立非零元素節點 |
| `Matrix()` | 建立矩陣 |
| `Copy()` | 深層複製矩陣 |
| `Clear()` | 釋放所有節點 |
| `Insert()` | 新增、更新及刪除元素 |
| `Get()` | 取得指定座標的數值 |
| `GetRows()` | 取得矩陣列數 |
| `GetCols()` | 取得矩陣行數 |
| `GetTerms()` | 計算非零元素數量 |
| `SparseDisplay()` | 顯示稀疏矩陣資料 |
| `operator+` | 矩陣相加 |
| `operator-` | 矩陣相減 |
| `operator*` | 矩陣相乘 |
| `Transpose()` | 矩陣轉置 |
| `operator=` | 指定矩陣 |
| `operator>>` | 輸入矩陣 |
| `operator<<` | 輸出矩陣 |
| `Display()` | 顯示完整矩陣及稀疏矩陣 |
| `Menu()` | 顯示功能選單 |

完整程式碼放在本次作業的 `.cpp` 檔案中。

---

## 三、效能分析

令：

- $r$：矩陣列數。
- $c$：矩陣行數。
- $s$：目前矩陣的非零元素數量。
- $s_A$：矩陣 A 的非零元素數量。
- $s_B$：矩陣 B 的非零元素數量。
- $t$：運算結果的非零元素數量。

本次使用單向 Linked List 儲存矩陣，因此尋找元素與插入元素時，可能需要從串列開頭開始搜尋。

### 時間複雜度

| 函式 | 時間複雜度 | 原因 |
|---|---|---|
| `Matrix()` | $O(1)$ | 只需要設定矩陣大小與指標 |
| `Insert()` | $O(s)$ | 最壞情況需要尋找整條串列 |
| `Get()` | $O(s)$ | 最壞情況需要走訪所有非零元素 |
| `GetRows()` | $O(1)$ | 直接回傳列數 |
| `GetCols()` | $O(1)$ | 直接回傳行數 |
| `GetTerms()` | $O(s)$ | 需要計算所有節點 |
| `SparseDisplay()` | $O(s)$ | 逐一走訪並輸出非零元素 |
| `Copy()` | $O(s)$ | 逐一複製所有節點 |
| `Clear()` | $O(s)$ | 逐一釋放所有節點 |
| `operator=` | $O(s_A+s_B)$ | 清除舊資料並複製新資料 |
| `operator<<` | $O(rc)$ | 依序輸出完整矩陣 |
| `Transpose()` | $O(s^2)$ 最壞 | 每個節點都可能需要重新尋找插入位置 |

### 矩陣加法與減法

本次加法與減法都使用兩層迴圈走訪完整矩陣：

```cpp
for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
        double value = Get(i, j) + b.Get(i, j);
        result.Insert(i, j, value);
    }
}
```

兩層迴圈總共需要走訪：

$$
rc
$$

個座標。

每次計算時，可能需要呼叫兩次 `Get()`，分別搜尋 A 與 B。

因此搜尋部分的時間複雜度最壞為：

$$
O(rc(s_A+s_B))
$$

另外，每個非零結果都需要呼叫 `Insert()`。

如果結果有 $t$ 個非零元素，累積的插入成本最壞可以用：

$$
O(t^2)
$$

表示。

因此本次加法與減法的時間複雜度上界為：

$$
O(rc(s_A+s_B)+t^2)
$$

這裡的分析是根據目前實際程式碼進行，而不是直接將矩陣加法視為只有 $O(rc)$。

因為本次使用 Linked List，所以 `Get()` 並不像一般二維陣列一樣可以在 $O(1)$ 時間直接取得元素。

### 矩陣乘法

假設：

$$
A_{m\times n}
$$

$$
B_{n\times p}
$$

本次使用三層迴圈計算矩陣乘法。

總共需要進行：

$$
mnp
$$

次乘積與累加計算。

每次計算時都會呼叫：

```cpp
Get(i, k)
```

以及：

```cpp
b.Get(k, j)
```

因此搜尋部分最壞為：

$$
O(mnp(s_A+s_B))
$$

結果矩陣最多有 $t$ 個非零元素，還需要考慮 `Insert()` 的搜尋成本。

因此時間複雜度上界為：

$$
O(mnp(s_A+s_B)+t^2)
$$

目前的寫法主要是使用一般矩陣乘法的基礎邏輯，再透過 `Get()` 取得稀疏矩陣元素。

這種方式容易理解及驗證，但沒有完全利用稀疏矩陣只儲存非零元素的特性進行運算最佳化。

### 矩陣轉置

本次轉置只需要走訪原本的非零元素：

```cpp
while (current != 0)
```

如果矩陣有 $s$ 個非零元素，就需要進行 $s$ 次座標交換。

但是每次插入新矩陣時：

```cpp
result.Insert(current->col,
              current->row,
              current->value);
```

仍然可能需要搜尋目前結果串列。

因此最壞時間複雜度為：

$$
O(s^2)
$$

這也是本次使用基礎 Linked List 實作時需要考慮的部分。

### 空間複雜度

本次不計算原本輸入矩陣所占用的空間，以下為各操作額外使用的空間。

| 函式 | 額外空間複雜度 | 原因 |
|---|---|---|
| `Get()` | $O(1)$ | 只使用指標走訪 |
| `Insert()` | $O(1)$ | 單次最多建立一個節點 |
| `GetTerms()` | $O(1)$ | 只使用計數器及指標 |
| `SparseDisplay()` | $O(1)$ | 只使用指標走訪 |
| `Clear()` | $O(1)$ | 只使用暫時指標 |
| `Copy()` | $O(s)$ | 需要建立新的複製節點 |
| `operator+` | $O(t)$ | 建立結果矩陣 |
| `operator-` | $O(t)$ | 建立結果矩陣 |
| `operator*` | $O(t)$ | 建立結果矩陣 |
| `Transpose()` | $O(s)$ | 建立新的轉置矩陣 |

如果矩陣大小為：

$$
r\times c
$$

一般完整矩陣需要儲存：

$$
rc
$$

個元素。

而本次 Sparse Matrix 只需要建立：

$$
s
$$

個節點。

因此矩陣儲存所需空間為：

$$
O(s)
$$

不過每個節點除了數值外，還需要額外儲存 `row`、`col` 及 `next`，所以當矩陣中的非零元素很多時，不一定會比二維陣列節省實際記憶體。

---

## 四、測試與驗證

### 測試一：正常矩陣運算

第一個矩陣 A：

```text
2 2
1 0
2 3
```

第二個矩陣 B：

```text
2 2
0 4
5 0
```

代表：

$$
A=
\begin{bmatrix}
1&0\\
2&3
\end{bmatrix}
$$

$$
B=
\begin{bmatrix}
0&4\\
5&0
\end{bmatrix}
$$

#### 矩陣加法

$$
A+B=
\begin{bmatrix}
1&4\\
7&3
\end{bmatrix}
$$

預期輸出：

```text
Matrix View:
1       4
7       3

Sparse View:
Sparse Matrix: 2 x 2
Nonzero terms: 4
Row     Col     Value
0       0       1
0       1       4
1       0       7
1       1       3
```

#### 矩陣減法

$$
A-B=
\begin{bmatrix}
1&-4\\
-3&3
\end{bmatrix}
$$

預期輸出：

```text
Matrix View:
1       -4
-3      3

Sparse View:
Sparse Matrix: 2 x 2
Nonzero terms: 4
Row     Col     Value
0       0       1
0       1       -4
1       0       -3
1       1       3
```

#### 矩陣乘法

$$
AB=
\begin{bmatrix}
0&4\\
15&8
\end{bmatrix}
$$

預期輸出：

```text
Matrix View:
0       4
15      8

Sparse View:
Sparse Matrix: 2 x 2
Nonzero terms: 3
Row     Col     Value
0       1       4
1       0       15
1       1       8
```

這筆測試可以確認矩陣輸入、輸出、加法、減法、乘法，以及運算結果中零元素是否被正確略過。

---

### 測試二：相加後變成零

第一個矩陣：

$$
A=
\begin{bmatrix}
1&2\\
0&3
\end{bmatrix}
$$

第二個矩陣：

$$
B=
\begin{bmatrix}
-1&4\\
0&-3
\end{bmatrix}
$$

輸入資料：

```text
2 2
1 2
0 3
2 2
-1 4
0 -3
```

相加結果：

$$
A+B=
\begin{bmatrix}
0&6\\
0&0
\end{bmatrix}
$$

預期 Sparse View：

```text
Sparse Matrix: 2 x 2
Nonzero terms: 1
Row     Col     Value
0       1       6
```

其中：

$$
1+(-1)=0
$$

以及：

$$
3+(-3)=0
$$

因此結果矩陣只需要儲存一個非零元素。

這筆測試可以確認 `Insert()` 是否會自動略過運算後為 0 的元素。

---

### 測試三：非方陣轉置

第一個矩陣 A：

```text
2 3
1 0 2
0 3 0
```

第二個矩陣 B：

```text
2 3
0 4 0
5 0 6
```

代表：

$$
A=
\begin{bmatrix}
1&0&2\\
0&3&0
\end{bmatrix}
$$

$$
B=
\begin{bmatrix}
0&4&0\\
5&0&6
\end{bmatrix}
$$

選擇：

```text
Choose: 4
1. Transpose A
2. Transpose B
Choose: 1
```

A 轉置後：

$$
A^T=
\begin{bmatrix}
1&0\\
0&3\\
2&0
\end{bmatrix}
$$

預期輸出：

```text
Transpose A:

Matrix View:
1       0
0       3
2       0

Sparse View:
Sparse Matrix: 3 x 2
Nonzero terms: 3
Row     Col     Value
0       0       1
1       1       3
2       0       2
```

其中原本位於：

```text
[0,2,2]
```

的節點，轉置後會變成：

```text
[2,0,2]
```

接著選擇：

```text
Choose: 5
```

確認 A 已經被更新，而 B 仍然維持原本的矩陣。

這筆測試可以確認：

1. 矩陣列數與行數是否正確交換。
2. 非零元素座標是否正確交換。
3. 零元素是否仍然不儲存。
4. 轉置結果是否有儲存回原本矩陣。
5. 是否只修改使用者選擇的矩陣。

---

### 測試四：連續轉置兩次

使用測試三的矩陣 A：

$$
A=
\begin{bmatrix}
1&0&2\\
0&3&0
\end{bmatrix}
$$

第一次轉置：

$$
A^T=
\begin{bmatrix}
1&0\\
0&3\\
2&0
\end{bmatrix}
$$

第二次轉置：

$$
(A^T)^T=
\begin{bmatrix}
1&0&2\\
0&3&0
\end{bmatrix}
$$

預期回到原本的矩陣。

這筆測試可以確認：

- 指定運算子是否正常運作。
- 深層複製是否正確。
- 原本矩陣節點是否有被清除。
- 新的矩陣資料是否有正確儲存。
- 連續轉置是否能恢復原本矩陣。

---

### 測試五：矩陣尺寸不相符

矩陣 A：

$$
A_{2\times3}
$$

矩陣 B：

$$
B_{2\times3}
$$

輸入資料：

```text
2 3
1 0 2
0 3 0
2 3
0 4 0
5 0 6
```

加法與減法需要兩個矩陣具有相同的列數與行數，因此可以進行：

$$
A+B
$$

$$
A-B
$$

但是矩陣乘法需要：

$$
A.cols=B.rows
$$

目前：

$$
3\neq2
$$

因此無法直接相乘。

預期錯誤訊息：

```text
Error: Cannot multiply matrices!
```

接著將 A 轉置：

$$
A_{3\times2}
$$

此時：

$$
A.cols=2
$$

$$
B.rows=2
$$

就可以進行：

$$
A_{3\times2}B_{2\times3}
$$

結果矩陣大小為：

$$
3\times3
$$

預期結果：

$$
AB=
\begin{bmatrix}
0&4&0\\
15&0&18\\
0&8&0
\end{bmatrix}
$$

預期 Sparse View：

```text
Sparse Matrix: 3 x 3
Nonzero terms: 4
Row     Col     Value
0       1       4
1       0       15
1       2       18
2       1       8
```

這筆測試可以確認矩陣尺寸判斷，以及轉置後的矩陣是否能正確參與後續運算。

---

### 測試六：零矩陣

矩陣 A：

$$
A=
\begin{bmatrix}
0&0\\
0&0
\end{bmatrix}
$$

矩陣 B：

$$
B=
\begin{bmatrix}
1&0\\
0&2
\end{bmatrix}
$$

輸入資料：

```text
2 2
0 0
0 0
2 2
1 0
0 2
```

矩陣 A 雖然有四個位置，但沒有任何非零元素。

因此：

```cpp
first = 0;
```

預期 Sparse View：

```text
Sparse Matrix: 2 x 2
Nonzero terms: 0
Row     Col     Value
```

相加結果：

$$
A+B=
\begin{bmatrix}
1&0\\
0&2
\end{bmatrix}
$$

相乘結果：

$$
AB=
\begin{bmatrix}
0&0\\
0&0
\end{bmatrix}
$$

這筆測試可以確認當 Linked List 為空時，程式是否仍然能正確進行矩陣運算及輸出。

---

### 測試七：非法矩陣尺寸

輸入：

```text
0 3
```

或者：

```text
-1 2
```

預期顯示：

```text
Error: Invalid matrix size!
```

由於本次程式要求矩陣列數及行數必須大於 0，因此遇到非法尺寸時會停止此次輸入。

這筆測試可以確認矩陣建構前的輸入檢查是否正常。

---

### 測試結果整理

| 測試項目 | 預期結果 |
|---|---|
| 矩陣相加 | 對應元素正確相加 |
| 矩陣相減 | 對應元素正確相減 |
| 矩陣相乘 | 依照矩陣乘法公式計算 |
| 零元素略過 | 不建立零元素節點 |
| 相加後變成零 | 結果不儲存該座標 |
| 非方陣轉置 | 列數與行數正確交換 |
| 選擇轉置 A | 只更新 A |
| 選擇轉置 B | 只更新 B |
| 連續轉置兩次 | 恢復原本矩陣 |
| 尺寸不相符 | 顯示錯誤訊息 |
| 零矩陣 | 非零元素數量為 0 |
| 非法尺寸 | 顯示輸入錯誤 |

### 測試限制

本次矩陣元素使用 `double` 儲存，因此可以處理整數及小數。

不過程式目前使用：

```cpp
if (value == 0)
```

直接判斷數值是否為 0。

對於一般整數矩陣及簡單小數運算沒有問題，但如果進行較複雜的浮點數計算，可能會受到浮點數精度影響，使理論上應該為 0 的結果出現極小的誤差。

另外，本次加法、減法與乘法雖然使用 Sparse Matrix 儲存資料，但仍然採用走訪完整矩陣座標的方式計算，沒有針對非零元素進行進一步的運算最佳化。

本次主要目的是使用基礎 Linked List 完成矩陣 ADT 及各種運算，因此先以容易理解、方便驗證的方式實作。

---

## 五、效能量測（Measuring）

### 量測方式

本次使用 Windows PowerShell 的 `Measure-Command` 測量程式執行時間，並透過 `.TotalMilliseconds` 取得毫秒（ms）數值，不需要修改 C++ 原始碼。

測試使用已編譯的 `datahomework4.exe`，路徑為 `.\x64\Debug\datahomework4.exe`。每組使用相同輸入資料執行三次，取算術平均值。

量測方式範例：

```powershell
$result = 1..3 | ForEach-Object {
    (Measure-Command {
"3 3
1 0 2
0 3 0
4 0 5
3 3
0 6 0
7 0 8
0 9 0
1
2
3
0" | & ".\x64\Debug\datahomework4.exe"
    }).TotalMilliseconds
}

$result
"平均執行時間(ms)：$(($result | Measure-Object -Average).Average)"
```

### 測試資料

矩陣 A：

$$
A=
\begin{bmatrix}
1&0&2\\
0&3&0\\
4&0&5
\end{bmatrix}
$$

矩陣 B：

$$
B=
\begin{bmatrix}
0&6&0\\
7&0&8\\
0&9&0
\end{bmatrix}
$$

兩個矩陣皆為 3 × 3，A 有 5 個非零元素，B 有 4 個非零元素。

### 測試項目

| 測試組別 | 選單輸入 | 測試內容 |
|---|---|---|
| 第一組 | `1 2 3 0` | 矩陣加法、減法、乘法 |
| 第二組 | `4 1 0` | 矩陣 A 轉置 |
| 第三組 | `1 2 3 4 1 4 2 5 0` | 加法、減法、乘法、A 轉置、B 轉置、顯示矩陣 |

各組皆先輸入相同的矩陣 A、B，再依序執行上述選單操作。第三組的兩次轉置分別更新 A 與 B。

### 實際量測結果

| 測試項目 | 第一次(ms) | 第二次(ms) | 第三次(ms) | 平均(ms) |
|---|---:|---:|---:|---:|
| 矩陣加、減、乘法 | 21.5913 | 11.4396 | 11.5586 | 14.8632 |
| 矩陣 A 轉置 | 23.8272 | 11.5250 | 11.5191 | 15.6238 |
| 全部功能 | 22.5764 | 12.4980 | 12.3134 | 15.7959 |

平均值計算如下：

第一組：

$$
\frac{21.5913+11.4396+11.5586}{3}
=14.8631666667\text{ ms}
\approx14.8632\text{ ms}
$$

第二組：

$$
\frac{23.8272+11.5250+11.5191}{3}
=15.6237666667\text{ ms}
\approx15.6238\text{ ms}
$$

第三組：

$$
\frac{22.5764+12.4980+12.3134}{3}
=15.7959333333\text{ ms}
\approx15.7959\text{ ms}
$$

### 測試結果分析

第一組平均執行時間為 14.8632 ms，第二組為 15.6238 ms，第三組為 15.7959 ms。

三組測試的第一次執行時間皆比第二次及第三次高。可能與程式首次啟動、作業系統排程、快取或其他環境因素有關，但僅憑這三組數據無法確定原因。

本次量測包含：

- 程式啟動時間。
- 矩陣資料輸入。
- 選單操作。
- 矩陣運算。
- 結果輸出。
- 程式結束。

因此，第二組的 15.6238 ms 並不是單獨執行 `Transpose()` 函式所需要的時間，第一組也無法分別得知加法、減法與乘法各自的耗時。三組操作內容不同，不能直接用平均時間判斷哪一個演算法比較快。

本次測試使用 3 × 3 的小型矩陣，主要確認可以使用 PowerShell 取得實際執行時間。若要進一步比較不同矩陣大小或非零元素數量對效能的影響，應增加測試資料規模並重複量測。

此外，程式使用 Linked List 儲存非零元素，`Get()` 與 `Insert()` 在最壞情況下需要走訪串列。當矩陣規模及非零元素數量增加時，搜尋成本也可能提高。這部分與第三章的時間複雜度分析相互對應，但本次小型測試不足以驗證漸近成長趨勢。

本次使用者另有一筆 24.5281 ms 的預備測試，因不屬於上述三次正式量測，未納入平均值。

---

## 六、心得討論

這次作業與上次的多項式 ADT 有部分相似的地方，都是使用 Linked List 儲存資料，但這次需要處理的是矩陣中的座標關係，而不只是單一的指數順序。

一開始我將矩陣想成一般的二維陣列，認為每個位置都需要儲存一個數值。後來理解 Sparse Matrix 的概念後，才發現如果矩陣中有大量的 0，其實只需要記錄非零元素的位置及數值。

例如一個 `3 × 3` 的矩陣共有 9 個位置，但如果只有 3 個非零元素，就只需要建立 3 個節點。當程式需要取得沒有儲存的座標時，再透過 `Get()` 回傳 0。

這次比較需要注意的是 `Insert()` 的實作。除了新增節點之外，還需要處理相同座標更新、零元素刪除、插入串列開頭，以及插入中間或尾端等情況。如果沒有正確處理 `previous` 與 `current` 的關係，就可能破壞原本的 Linked List。

矩陣轉置的部分，一開始比較容易將列數與行數混淆。後來將轉置理解成交換 `row` 與 `col`，再配合非方陣測試，就比較容易確認程式是否正確。

另外，這次也重新使用了之前學過的深層複製、指定運算子與 Destructor。

因為矩陣是透過指標儲存資料，如果只複製 `first` 的位址，兩個矩陣就會共用同一條 Linked List。透過 `Copy()` 重新建立節點，才能讓每個矩陣擁有獨立的資料。

這個部分也讓我理解為什麼轉置後可以使用：

```cpp
A = A.Transpose();
```

將結果儲存回原本的矩陣。程式會先建立新的轉置矩陣，再透過指定運算子清除舊資料並複製新資料。

最後，在矩陣運算方面，本次先使用比較基礎的方式，透過 `Get()` 取得指定座標，再進行加法、減法及乘法。雖然這種方式在效能上還有改善空間，但可以先確認矩陣運算的正確性，也能將之前學過的 Linked List、指標、類別、運算子多載及動態記憶體管理整合在同一個程式中。
