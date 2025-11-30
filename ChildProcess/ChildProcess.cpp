#include <iostream>
#include <Windows.h>
#include <conio.h>

using namespace std;

int main(int argc, char* argv[])
{
	setlocale(LC_ALL, "RU-ru");

	HANDLE hThread;
	hThread = (HANDLE)atoi(argv[1]);

	bool running = true;

	while (running) {
		cout << "[1] - Остановить\n" << "[2] - Продолжить\n" << "[3] - Выход\n";
		char answer = _getch();

		if (answer == '1') {
			SuspendThread(hThread);
		}
		else if (answer == '2') {
			ResumeThread(hThread);
		}
		else if (answer == '3') {
			running = false;
		}

		system("cls");
	}
}
