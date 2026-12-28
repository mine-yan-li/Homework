
#include <iostream>
using namespace std;

class Matrix; //前置宣告，讓MatrixNode的friend能辨識Matrix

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

class Matrix {
    friend istream& operator>>(istream& is, Matrix& m);
    friend ostream& operator<<(ostream& os, const Matrix& m);

private:
    int rows;
    int cols;
    MatrixNode* first;

    void Clear() {
        MatrixNode* current = first;

        while (current != 0) {
            MatrixNode* temp = current;
            current = current->next;
            delete temp; //釋放節點
        }

        first = 0;
    }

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

public:
    Matrix(int rows = 0, int cols = 0) {
        this->rows = rows;
        this->cols = cols;
        first = 0;
    }

    Matrix(const Matrix& m) {
        Copy(m); //深層複製
    }

    ~Matrix() {
        Clear(); //釋放所有節點
    }

    Matrix& operator=(const Matrix& m) {
        if (this != &m) { //防止自己指定自己
            Clear();
            Copy(m);
        }

        return *this;
    }

    void Insert(int row, int col, double value) {
        if (row < 0 || row >= rows || col < 0 || col >= cols) {
            return; //座標超出範圍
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

                delete current; //移除零元素
            }
            else {
                current->value = value; //更新原有元素
            }

            return;
        }

        if (value == 0) {
            return; //不儲存零元素
        }

        MatrixNode* newNode = new MatrixNode(row, col, value);

        if (previous == 0) {
            newNode->next = first;
            first = newNode; //插入串列開頭
        }
        else {
            newNode->next = current;
            previous->next = newNode; //插入中間或尾端
        }
    }

    double Get(int row, int col) const {
        MatrixNode* current = first;

        while (current != 0) {
            if (current->row == row && current->col == col) {
                return current->value; //找到指定元素
            }

            if (current->row > row ||
                (current->row == row && current->col > col)) {
                return 0; //利用排序提早結束
            }

            current = current->next;
        }

        return 0; //不存在的元素視為0
    }

    int GetRows() const {
        return rows;
    }

    int GetCols() const {
        return cols;
    }

    int GetTerms() const {
        int count = 0;
        MatrixNode* current = first;

        while (current != 0) {
            count++;
            current = current->next;
        }

        return count; //非零元素數量
    }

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

    Matrix operator+(const Matrix& b) const {
        Matrix result(rows, cols);

        if (rows != b.rows || cols != b.cols) {
            cout << "Error: Matrix size is different!" << endl;
            return result;
        }

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                double value = Get(i, j) + b.Get(i, j);
                result.Insert(i, j, value); //對應元素相加
            }
        }

        return result;
    }

    Matrix operator-(const Matrix& b) const {
        Matrix result(rows, cols);

        if (rows != b.rows || cols != b.cols) {
            cout << "Error: Matrix size is different!" << endl;
            return result;
        }

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                double value = Get(i, j) - b.Get(i, j);
                result.Insert(i, j, value); //對應元素相減
            }
        }

        return result;
    }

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
                    sum += Get(i, k) * b.Get(k, j); //乘積累加
                }

                result.Insert(i, j, sum);
            }
        }

        return result;
    }

    Matrix Transpose() const {
        Matrix result(cols, rows); //交換矩陣大小
        MatrixNode* current = first;

        while (current != 0) {
            result.Insert(
                current->col,
                current->row,
                current->value
            ); //交換row與col

            current = current->next;
        }

        return result;
    }

};

istream& operator>>(istream& is, Matrix& m) {
    int rows, cols;

    cout << "Enter rows and columns: ";
    is >> rows >> cols;

    if (!is || rows <= 0 || cols <= 0) {
        cout << "Error: Invalid matrix size!" << endl;
        is.setstate(ios::failbit);
        return is;
    }

    Matrix temp(rows, cols); //建立暫時矩陣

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

    m = temp; //輸入成功後更新矩陣
    return is;
}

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
                os << 0 << "\t"; //還原未儲存的零元素
            }
        }

        os << endl;
    }

    return os;
}

void Display(const Matrix& m) {
    cout << "\nMatrix View:" << endl;
    cout << m << endl;

    cout << "Sparse View:" << endl;
    m.SparseDisplay();

    cout << endl;
}

void Menu() {
    cout << "========================" << endl;
    cout << "     Sparse Matrix" << endl;
    cout << "========================" << endl;
    cout << "1. (A + B)" << endl;
    cout << "2. (A - B)" << endl;
    cout << "3. (A * B)" << endl;
    cout << "4. Transpose" << endl;
    cout << "5. Show A and B" << endl;
    cout << "0. Exit" << endl;
    cout << "Choose: ";
}

int main() {
    Matrix A;
    Matrix B;
    int choice;

    cout << "Input Matrix A" << endl;

    if (!(cin >> A)) {
        return 0;
    }

    cout << "\nInput Matrix B" << endl;

    if (!(cin >> B)) {
        return 0;
    }

    do {
        Menu();

        if (!(cin >> choice)) {
            break;
        }

        switch (choice) {
        case 1:
            cout << "\nA + B =" << endl;

            if (A.GetRows() != B.GetRows() ||
                A.GetCols() != B.GetCols()) {
                cout << "Error: Matrix size is different!" << endl;
            }
            else {
                Display(A + B);
            }

            break;

        case 2:
            cout << "\nA - B =" << endl;

            if (A.GetRows() != B.GetRows() ||
                A.GetCols() != B.GetCols()) {
                cout << "Error: Matrix size is different!" << endl;
            }
            else {
                Display(A - B);
            }

            break;

        case 3:
            cout << "\nA * B =" << endl;

            if (A.GetCols() != B.GetRows()) {
                cout << "Error: Cannot multiply matrices!" << endl;
            }
            else {
                Display(A * B);
            }

            break;

        case 4: {
            int select;

            cout << "\n1. Transpose A" << endl;
            cout << "2. Transpose B" << endl;
            cout << "Choose: ";
            cin >> select;

            if (select == 1) {
                A = A.Transpose(); //儲存A轉置後的結果
                cout << "\nTranspose A:" << endl;
                Display(A);
            }
            else if (select == 2) {
                B = B.Transpose(); //儲存B轉置後的結果
                cout << "\nTranspose B:" << endl;
                Display(B);
            }
            else {
                cout << "Invalid Choice!" << endl;
            }

            break;
        }
        case 5:
            cout << "\nMatrix A:" << endl;
            Display(A);

            cout << "Matrix B:" << endl;
            Display(B);

            break;

        case 0:
            cout << "Program End." << endl;
            break;

        default:
            cout << "Invalid Choice!" << endl;
        }

    } while (choice != 0);

    return 0;
}
