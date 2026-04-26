#include<iostream>
#include <Windows.h>
#include <utility>

//pair часто используют, чтобы вернуть два значения из функции.
std::pair<int, int> getMinMax(int a, int b) {
	if (a < b)
		return std::make_pair(a, b);
	else
		return std::make_pair(b, a);
}

//std::forward
// две версии функции
void foo(int& x) 
{
	std::cout << "lvalue\n";
}

void foo(int&& x) 
{
	std::cout << "rvalue\n";
}

// универсальная обёртка
template<typename Type>
void wrapper(Type&& arg) 
{
	//используем std::forward
	foo(std::forward<Type>(arg));
}

int main()
{
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);

	//std::pair - Шаблон для хранения двух значений (разных или одинаковых типов).
	std::cout << "\n\t\tstd::pair\n";
	std::cout << "Пример использования std::pair:\n";
	std::pair<int, std::string> myPair(3, "Hello");
	std::cout << "First: " << myPair.first << ", Second: " << myPair.second << "\n";
	//Также можно использовать std::make_pair для создания пары:
	std::cout << "Пример использования std::make_pair:\n";
	auto anotherPair = std::make_pair(21.9, true);
	std::cout << "First: " << anotherPair.first << ", Second: " << anotherPair.second << "\n";
	//использование функции для получения минимального и максимального значения из двух чисел:
	// функция getMinMax возвращает пару, где first - минимальное значение, а second - максимальное.
	std::cout << "Получение минимального и максимального значения из двух чисел:\n";
	auto result = getMinMax(5, 2);
	std::cout << "min: " << result.first
		<< ", max: " << result.second << "\n";
	//работа с массивами:
	std::cout << "Работа с массивами:\n";
	std::pair<int, int> arr[3] = {{1, 10},{2, 20},{3, 30}};
	for (int i = 0; i < 3; i++) {
		std::cout <<"Первое значение: " << arr[i].first << ", Второе значение: " << arr[i].second << "\n";
	}


	//std::move - Функция для передачи владения ресурсами, позволяющая оптимизировать производительность.
	std::cout << "\n\t\tstd::move\n";
	std::string a = "Hello";
	//создается копия строки a в b, при этом оба объекта (a и b) владеют своими ресурсами, и изменения в одном не влияют на другой.
	std::string b = a;
	std::cout << "После копирования:\n";
	std::cout << "a = " << a << "\n";
	std::cout << "b = " << b << "\n";
	//c помощью std::move(перенос) мы передаем владение ресурсами от a к c, а a становится "пустой" (обычно).
	std::string c = std::move(a);
	std::cout << "\nПосле move:\n";
	//std::cout << "a = " << a << "\n";
	std::cout << "c = " << c << "\n";


	//std::forward - Функция для сохранения категории значения (lvalue или rvalue) при передаче аргументов в шаблонных функциях.
	//lvalue — объект с именем и адресом (переменная).
	//rvalue — временное значение без имени(например, 10 или x + 5).
	std::cout << "\n\t\tstd::forward\n";
	int x = 10;
	//передаем lvalue и rvalue в обёртку, которая использует std::forward для правильной передачи категории значения.
	wrapper(x);      // lvalue
	wrapper(20);     // rvalue
	//В результате мы видим, что std::forward сохраняет категорию значения, и функция foo вызывается с правильной версией (lvalue или rvalue).


	//std::swap - Функция для обмена значениями между двумя объектами.
	std::cout << "\n\t\tstd::swap\n";
	int m = 5, n = 10;
	std::cout << "Перед swap: m = " << m << ", n = " << n << "\n";
	std::swap(m, n);
	std::cout << "После swap: m = " << m << ", n = " << n << "\n";


	//std::exchange - Функция для замены значения объекта и возврата его старого значения.
	std::cout << "\n\t\tstd::exchange\n";
	int value = 42;
	int oldValue = std::exchange(value, 15);
	std::cout << "oldValue = " << oldValue << ", value = " << value << "\n";
	//В этом примере std::exchange заменяет значение переменной value на 15 и возвращает старое значение (42), которое сохраняется в oldValue.
	

	//std::as_const - Функция для получения константной ссылки на объект, предотвращая его изменение.
	std::cout << "\n\t\tstd::as_const\n";
	std::string s = "hello";
	auto& cs = std::as_const(s);

	// можно читать
	std::cout << "Первая буква: " << cs[0] << "\n";

	// нельзя менять
	// cs[0] = 'H'; - ошибка компиляции, так как cs является константной ссылкой на строку s, и попытка изменить её приводит к ошибке компиляции.
	// std::as_const полезна для обеспечения безопасности типов и предотвращения нежелательных изменений объектов, особенно при передаче их в функции, которые не должны изменять их состояние.


	return 0;
}