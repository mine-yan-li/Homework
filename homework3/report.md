Homework 3：Polynomial ADT
一、作業目的
本作業使用 C++ 建立 `Polynomial` 類別，以環狀鏈結串列（Circular Linked List）表示一元多項式。每個資料節點包含係數 `coef`、指數 `exp` 與鏈結指標 `link`，並使用 Header Node 作為串列的起點。程式需完成多項式輸入、輸出、複製、指定、加法、減法、乘法及代入求值等功能。
二、資料結構設計
1. Term
`Term` 儲存一個多項式項目，包含：
`coef`：整數係數。
`exp`：非負整數指數。
例如 `5x^3` 會以 `Term(5, 3)` 表示。
2. ChainNode<T>
`ChainNode<T>` 是鏈結串列節點，包含資料欄位 `data` 與指標 `link`。本作業使用 `ChainNode<Term>` 儲存多項式各項。
3. Chain<T>
`Chain<T>` 管理環狀鏈結串列。建立一個 Header Node，空串列時 Header Node 的 `link` 指回自己；非空串列的最後一個節點也會指回 Header Node。因此走訪時遇到 Header Node 即代表結束，不需要使用空指標作為結尾。
4. ChainIterator<T>
Iterator 用來依序走訪串列節點，提供解參考、箭頭運算子及遞增運算子。多項式加法與減法使用兩個 Iterator 同時走訪兩個已依指數遞減排列的多項式。
5. Available List
程式在 `ChainNode<T>` 中維護靜態 `available` 指標。刪除節點時不立即釋放記憶體，而是將節點放回可用空間串列；需要新節點時，優先取用可用節點，沒有可用節點才呼叫 `new`。所有多項式物件離開作用範圍後，透過 `ChainNode<Term>::ClearAvailable()` 釋放可用串列中的節點。
三、程式功能說明
`operator>>`：讀取項數及各項的係數、指數，建立多項式。輸入格式為 `n c1 e1 c2 e2 ...`。程式會依指數由大到小插入，並合併相同指數的項。
`operator<<`：依照多項式內容輸出較容易閱讀的代數式；零多項式輸出 `0`。
Copy Constructor：複製另一個多項式的節點資料，建立獨立串列。
`operator=`：先清除原本串列，再複製右側多項式；並檢查自我指定。
Destructor：由 `Chain` 解構子回收所有資料節點，並刪除 Header Node。
`operator+`：比較兩個多項式目前項目的指數。指數相同就相加係數；指數不同就先複製指數較大的項目。時間複雜度為 `O(m+n)`。
`operator-`：與加法類似，但第二個多項式的係數需反號。時間複雜度為 `O(m+n)`。
`operator*`：將第一個多項式的每一項與第二個多項式的每一項相乘，係數相乘、指數相加，再將相同指數的結果合併。
`Evaluate(float x)`：逐項計算 `coef * pow(x, exp)` 並累加結果。
四、輸入格式與測試案例
輸入格式：先輸入項數 `n`，接著輸入 `n` 組「係數 指數」。指數應為非負整數。每個多項式的輸入範例如下：
```text
3 3 2 2 1 1 0
```
代表：
`3x^2 + 2x + 1`
測試輸入：
```text
3 3 2 2 1 1 0
2 1 2 4 0
2
```
其中 A 為 `3x^2 + 2x + 1`，B 為 `x^2 + 4`，最後的 `2` 是求值時使用的 x。
預期主要結果：
```text
A = 3x^2 + 2x + 1
B = x^2 + 4
A + B = 4x^2 + 2x + 5
A - B = 2x^2 + 2x - 3
A * B = 3x^4 + 2x^3 + 13x^2 + 8x + 4
A(2) = 17
```
五、時間複雜度分析
令 A、B 的項數分別為 `m`、`n`，乘積結果最多有 `mn` 個乘積項，合併後的不同指數項數以 `k` 表示，且 `k <= mn`。
功能	時間複雜度	說明
輸入	`O(n^2)` 最壞情況	每次依序尋找插入位置並合併同指數項；若輸入已排序且無重複指數，可接近 `O(n)`
輸出	`O(n)`	每個節點走訪一次
Copy Constructor	`O(n)`	複製每個節點一次
Assignment	`O(m+n)`	清除原串列並複製新串列
Destructor	`O(n)`	將每個節點回收到 Available List
Addition	`O(m+n)`	兩個 Iterator 各自最多走訪一次
Subtraction	`O(m+n)`	兩個 Iterator 各自最多走訪一次
Multiplication	`O(mn*k)`，最壞 `O(m^2n^2)`	產生 `mn` 個乘積項，每次插入或合併需搜尋結果串列
Evaluate	`O(n)` 次項目計算	每個節點計算一次冪次並累加；若計入 `pow` 的實際成本，成本會依指數及函式實作而變動
六、效能測試
請在實際執行環境中，使用不同項數的輸入測量加法、減法、乘法與求值時間，並記錄編譯器、作業系統、測試項數及執行時間。此處不預填測量數字，以免將未實際執行的數據當成實驗結果。
測試組	A 項數	B 項數	加法時間	減法時間	乘法時間	求值時間
1	待測	待測	待測	待測	待測	待測
2	待測	待測	待測	待測	待測	待測
3	待測	待測	待測	待測	待測	待測
七、結論
本程式以環狀鏈結串列與 Header Node 儲存多項式，透過 Iterator 完成串列走訪。加法與減法利用指數遞減的排列特性，以線性走訪方式合併兩個多項式；乘法則逐項相乘並合併相同指數。Available List 可重複利用已刪除節點，降低反覆配置節點的需求。完成測試後，應確認輸入輸出、複製與指定、空多項式、相同指數合併及各項運算結果均正確。
八、開發紀錄
開發語言：C++
使用資料結構：Circular Linked List、Header Node、Iterator、Available List
程式檔案：`Homework3_main.cpp`
編譯標準：C++11
編譯指令：`g++ -std=c++11 -Wall -Wextra -pedantic Homework3_main.cpp -o Homework3`
> 提交前請補上個人資料、實際編譯器與測試環境、效能測量數據，以及老師要求的截圖或開發過程紀錄。
