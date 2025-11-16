#include <iostream>
#include <algorithm>
using namespace std;

class DynamicArray {
    protected:
        int *parr;
        int size;
    public:
        DynamicArray(int arr_size){
        size = arr_size;
        parr = new int[size];
        }
        ~DynamicArray(){
            delete []parr;
        }

        void print(){
            for (int i = 0; i < size; i++){
                cout << parr[i] << " " << endl;
            }
        }
        
        void set(int value, int index){
            if (index < 0 || index >= size){
                cout << "Index out of bounds!" << endl;
                return;
            }
            if (value < -100 || value > 100){
                cout << "Value is not in range from -100 to 100!" << endl;
                return;
            }
            parr[index] = value;
        }
        
        int get(int index){
            if (index < 0 || index >= size){
                cout << "Index out of bounds!" << endl;
                return 0;
            }
            return parr[index];
        }
        //Конструктор копирования
        DynamicArray(const DynamicArray& other){
            size = other.size;
            parr = new int[size];
            for (int i = 0; i < size; i++){
                parr[i] = other.parr[i];
            }
        }
        //Добавление в конец
        void addToEnd(int new_value){
            if (new_value < -100 || new_value > 100){
                cout << "Value is not in range from -100 to 100!" << endl;
                return;
            }
            int *new_parr = new int[size + 1];
            for (int i = 0; i < size; i++){
                new_parr[i] = parr[i];
            }
            new_parr[size] = new_value;
            delete []parr;
            parr = new_parr;
            size = size + 1;
            cout << "Add new value in the end: " << new_value << endl;
        }
        //Сложение и вычитание массивов
        void add(const DynamicArray& other) {
            for (int i = 0; i < size; i++) {
                if (i < other.size) {
                    parr[i] = parr[i] + other.parr[i];
                }
            }
        }
        void subtract(const DynamicArray& other) {
            for (int i = 0; i < size; i++) {
                if (i < other.size) {
                    parr[i] = parr[i] - other.parr[i];
                }
            }
        }
    
};
class ChildDynamicArray: public DynamicArray{
    public:
        using DynamicArray::DynamicArray;
        
        double average(){
            if (size == 0) return 0.0;
            int summ = 0;
            for (int i = 0; i < size; i++){
                summ += parr[i];
            }
            return summ/size;
        }

        double median(){
            if (size == 0) return 0.0;
            int* array = new int[size];

            for (int i = 0; i < size; i++){
                array[i] = parr[i]; 
            }
            sort(array, array + size);

            double medi;
            if (size % 2 == 0) 
                medi = (array[size/2 - 1] + array[size/2]) / 2.0;
            else 
                medi = array[size/2];

            delete[] array;
            return medi;
        }
        
        double min_val(){
            if (size == 0) return 0.0;
            int mina = parr[0];
            for (int i = 0; i < size; i++){
                if (parr[i] < mina){
                    mina = parr[i];
                }
            }
            return mina;
        }

        double max_val(){
            if (size == 0) return 0.0;
            int maxa = parr[0];
            for (int i = 0; i < size; i++){
                if (parr[i] > maxa){
                    maxa = parr[i];
                }
            }
            return maxa;
        }

};

int main(){
    // DynamicArray arr(3);
    // //Задание 1
    // arr.set(3, 0);
    // arr.set(5, 1);
    // arr.set(7, 2);
    // cout << "First array: " << endl ;
    // arr.print();

    // //Задание 2
    // DynamicArray arr2 = arr;
    // cout << "Copied array: " << endl;
    // arr2.print();
    
    // //Задание 3
    // arr.addToEnd(9);
    // cout << "After adding to end: " << endl;
    // arr.print();
    
    // //Задание 4
    // cout << "===================================================================" << endl;
    // DynamicArray arr3(3);
    // arr3.set(5, 0);
    // arr3.set(7, 1);
    // arr3.set(9, 2);
    
    // DynamicArray arr4 = arr;
    // cout << "First array: " << endl;
    // arr.print();
    // cout << "Second array: " << endl;
    // arr3.print();

    // cout << "===================================================================" << endl;
    // arr.add(arr3);
    // cout << "After addition: " << endl;
    // arr.print();
    
    // cout << "===================================================================" << endl;
    // arr4.subtract(arr3);
    // cout << "After subtraction: " << endl;
    // arr4.print();
    cout << "\nFUNCTIONS FOR THE CHILD CLASS:" << endl;
    ChildDynamicArray chArr(4);
    chArr.set(1, 0);
    chArr.set(3, 1);
    chArr.set(5, 2);
    chArr.set(7, 3);
    cout << "\nEven number test" << endl;
    chArr.print();
    cout << "Average: " << chArr.average() << endl;
    cout << "Median: " << chArr.median() << endl;
    cout << "Min: " << chArr.min_val() << endl;
    cout << "Max: " << chArr.max_val() << "\n" << endl;

    cout << "Odd number test" << endl;
    ChildDynamicArray chArr2(5);
    chArr2.set(1, 0);
    chArr2.set(3, 1);
    chArr2.set(5, 2);
    chArr2.set(7, 3);
    chArr2.set(9, 4);
    chArr2.print();
    cout << "Average: " << chArr2.average() << endl;
    cout << "Median: " << chArr2.median() << endl;
    cout << "Min: " << chArr2.min_val() << endl;
    cout << "Max: " << chArr2.max_val() << endl;

    cout << "\nBasic methods test" << endl;
    chArr2.addToEnd(100);
    chArr2.print();

    return 0;
}