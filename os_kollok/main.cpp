#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <limits>
#include <algorithm>
#include <cmath>

using namespace std;

vector<unsigned long long> generate_fibonacci(int n)
{
    if (n < 0)
    {
        throw invalid_argument("n должно быть натуральным числом или 0");
    }

    if (n == 0)
    {
        return {};
    }

    vector<unsigned long long> fibonacci;
    fibonacci.reserve(n);

    if (n >= 1)
    {
        fibonacci.push_back(0);
    }
    if (n >= 2)
    {
        fibonacci.push_back(1);
    }

    for (int i = 2; i < n; ++i)
    {
        if (fibonacci[i-1] > numeric_limits<unsigned long long>::max() - fibonacci[i-2])
        {
            throw overflow_error("Переполнение при вычислении числа Фибоначчи для n = " + to_string(i));
        }
        fibonacci.push_back(fibonacci[i-1] + fibonacci[i-2]);
    }

    return fibonacci;
}

bool is_palindrome(int number)
{
    if (number < 0)
    {
        return false;
    }

    if (number < 10)
    {
        return true;
    }

    int original = number;
    int reversed = 0;

    while (number > 0)
    {
        if (reversed > (numeric_limits<int>::max() - (number % 10)) / 10) {
            return false;
        }
        reversed = reversed * 10 + (number % 10);
        number /= 10;
    }

    return original == reversed;
}

bool is_palindrome_string(int number)
{
    if (number < 0) return false;

    string str = to_string(number);
    int left = 0;
    int right = str.length() - 1;

    while (left < right) {
        if (str[left] != str[right])
        {
            return false;
        }
        left++;
        right--;
    }

    return true;
}

template<typename T>
class ListNode
{
public:
    T val;
    ListNode<T>* next;

    ListNode(T value = T{}, ListNode<T>* next_node = nullptr)
        : val(value), next(next_node) {}
};

template<typename T>
class LinkedList
{
private:
    ListNode<T>* head;

    void clear()
    {
        ListNode<T>* current = head;
        while (current)
        {
            ListNode<T>* next = current->next;
            delete current;
            current = next;
        }
        head = nullptr;
    }

public:
    LinkedList() : head(nullptr) {}

    ~LinkedList()
    {
        clear();
    }

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    void push_front(T value)
    {
        head = new ListNode<T>(value, head);
    }

    void push_back(T value)
    {
        if (!head)
        {
            head = new ListNode<T>(value);
            return;
        }

        ListNode<T>* current = head;
        while (current->next) {
            current = current->next;
        }
        current->next = new ListNode<T>(value);
    }

    void reverse_iterative()
    {
        ListNode<T>* previous = nullptr;
        ListNode<T>* current = head;
        ListNode<T>* next = nullptr;

        while (current)
        {
            next = current->next;
            current->next = previous;
            previous = current;
            current = next;
        }

        head = previous;
    }

    vector<T> to_vector() const
    {
        vector<T> result;
        ListNode<T>* current = head;
        while (current)
        {
            result.push_back(current->val);
            current = current->next;
        }
        return result;
    }

    ListNode<T>* get_head() const { return head; }

    size_t size() const
    {
        size_t count = 0;
        ListNode<T>* current = head;
        while (current)
        {
            count++;
            current = current->next;
        }
        return count;
    }
};

template<typename T>
void print_vector(const vector<T>& vec, const string& name = "")
{
    if (!name.empty())
    {
        cout << name << ": ";
    }
    cout << "[";
    for (size_t i = 0; i < vec.size(); ++i)
    {
        cout << vec[i];
        if (i < vec.size() - 1) cout << ", ";
    }
    cout << "]" << endl;
}

void print_palindrome_result(int number, bool result)
{
    cout << "Число " << number << (result ? " является" : " не является") << " палиндромом" << endl;
}

int main()
{
    try
    {
        cout << "Числа Фибоначчи" << endl;
        auto fibonacci = generate_fibonacci(15);
        print_vector(fibonacci, "Первые 15 чисел Фибоначчи");

        cout << endl << "Проверка палиндромов" << endl;
        vector<int> test_numbers = {0, 5, 121, 1221, 12321, -121, 123, 10, 1234321};

        for (int num : test_numbers)
        {
            bool result = is_palindrome(num);
            print_palindrome_result(num, result);
        }

        cout << endl << "Альтернативная реализация (через строку):" << endl;
        for (int num : test_numbers)
        {
            bool result = is_palindrome_string(num);
            print_palindrome_result(num, result);
        }

        cout << endl << "Разворот связного списка (итеративный)" << endl;
        LinkedList<int> list;
        for (int i = 1; i <= 6; ++i)
        {
            list.push_back(i);
        }

        cout << "Исходный список: ";
        print_vector(list.to_vector());
        cout << "Размер списка: " << list.size() << endl;

        list.reverse_iterative();
        cout << "Развернутый список: ";
        print_vector(list.to_vector());


        cout << endl << "Тест с пустым списком:" << endl;
        LinkedList<int> empty_list;
        cout << "Исходный пустой список: ";
        print_vector(empty_list.to_vector());
        empty_list.reverse_iterative();
        cout << "Развернутый пустой список: ";
        print_vector(empty_list.to_vector());

        cout << endl << "Тест с одним элементом:" << endl;
        LinkedList<int> single_list;
        single_list.push_back(42);
        cout << "Исходный список с одним элементом: ";
        print_vector(single_list.to_vector());
        single_list.reverse_iterative();
        cout << "Развернутый список с одним элементом: ";
        print_vector(single_list.to_vector());

        cout << endl << "Тест обработки ошибок" << endl;
        try
        {
            auto bad_fibonacci = generate_fibonacci(-3);
        }
        catch (const exception& e)
        {
            cout << "Ошибка: " << e.what() << endl;
        }

        try
        {
            auto large_fibonacci = generate_fibonacci(100);
        }
        catch (const exception& e)
        {
            cout << "Ошибка переполнения: " << e.what() << endl;
        }
    }

    catch (const exception& e)
    {
        cerr << "Непредвиденная ошибка: " << e.what() << endl;
        return 1;
    }

    return 0;
}
