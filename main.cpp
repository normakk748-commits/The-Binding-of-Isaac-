#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif
int main() {
#ifdef _WIN32
	SetConsoleCP(CP_UTF8); // ввод с клавиатуры
	SetConsoleOutputCP(CP_UTF8); // вывод на экран
#endif
	std::cout << "Привет, покемоны!" << std::endl;
	return 0;
}
