#include <iostream>
#include <Windows.h>
#include <conio.h>

using namespace std;

volatile int my_count = 0;
volatile bool counter_running = true;
DWORD WINAPI CounterThread() {
    while (counter_running) {
        my_count++;
        Sleep(1000);
    }
    return 0;
}

PROCESS_INFORMATION setUpProcess(wchar_t lpszAppName[]) {
    STARTUPINFO si;
    PROCESS_INFORMATION pi_app;

    ZeroMemory(&si, sizeof(STARTUPINFO));
    si.cb = sizeof(STARTUPINFO);

    if (!CreateProcess(NULL, lpszAppName, NULL, NULL, TRUE, CREATE_NEW_CONSOLE, NULL, NULL, &si, &pi_app)) {
        cout << "Процесс не был создан" << endl;
        _getch();
    }

    return pi_app;
}

void cleanup(PROCESS_INFORMATION pi_apps[]) {
    for (int i = 0; i < 5; i++)
    {
        if (pi_apps[i].hProcess != NULL)
        {
            TerminateProcess(pi_apps[i].hProcess, 0);
            CloseHandle(pi_apps[i].hProcess);
            CloseHandle(pi_apps[i].hThread);

            pi_apps[i].hProcess = NULL;
            /*pi_apps[i].hThread = NULL;
            pi_apps[i].dwProcessId = 0;
            pi_apps[i].dwThreadId = 0;*/
        }
    }
}

bool main_running = true;

int main()
{
    setlocale(LC_ALL, "RU-ru");

    wchar_t lpszAppNameChildProcess[255] = L"ChildProcess.exe ";
    wchar_t counter_thread_buffer[255] = L"";

    wchar_t lpszAppNameWord[] = L"C:\\Program Files\\Microsoft Office\\root\\Office16\\WINWORD.EXE";
    wchar_t lpszAppNameExcel[] = L"C:\\Program Files\\Microsoft Office\\root\\Office16\\EXCEL.EXE";
    wchar_t lpszAppNamePaint[] = L"C:\\WINDOWS\\system32\\mspaint.exe";
    wchar_t lpszAppNameNotepad[] = L"C:\\WINDOWS\\system32\\notepad.exe";

    HANDLE hThread;
    DWORD IDThread;

    hThread = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)CounterThread, NULL, HANDLE_FLAG_INHERIT, &IDThread);
    if (hThread == NULL)
    {
        return GetLastError();
    }

    _itow_s((int)hThread, counter_thread_buffer, 10);
    wcscat_s(lpszAppNameChildProcess, counter_thread_buffer);

    if (!SetHandleInformation(hThread, HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT))
    {
        return GetLastError();
    }

    PROCESS_INFORMATION pi_apps[5] = { 0 };

    while (main_running)
    {
        system("cls");
        cout << "Счётчик: " << my_count << endl;
        cout << "1. Microsoft Word\n2. Microsoft Excel\n3. Paint\n4. Notepad\n5. Управление счётчиком\n6. Закрыть все открытые процессы\n7. Выход" << endl;

        if (_kbhit())
        {
            switch (_getch())
            {
            case '1':
                if (pi_apps[0].hProcess == NULL)
                {
                    pi_apps[0] = setUpProcess(lpszAppNameWord);
                }
                else
                {
                    cout << "Процесс уже есть.";
                    _getch();
                }
                break;
            case '2':
                if (pi_apps[1].hProcess == NULL)
                {
                    pi_apps[1] = setUpProcess(lpszAppNameExcel);
                }
                else
                {
                    cout << "Процесс уже есть.";
                    _getch();
                }
                break;
            case '3':
                if (pi_apps[2].hProcess == NULL)
                {
                    pi_apps[2] = setUpProcess(lpszAppNamePaint);
                }
                else
                {
                    cout << "Процесс уже есть.";
                    _getch();
                }
                break;
            case '4':
                if (pi_apps[3].hProcess == NULL)
                {
                    pi_apps[3] = setUpProcess(lpszAppNameNotepad);
                }
                else
                {
                    cout << "Процесс уже есть.";
                    _getch();
                }
                break;
            case '5':
                if (pi_apps[4].hProcess == NULL)
                {
                    pi_apps[4] = setUpProcess(lpszAppNameChildProcess);
                }
                else
                {
                    cout << "Процесс уже есть.";
                    _getch();
                }
            case '6':
                cleanup(pi_apps);
                break;
            case '7':
                cleanup(pi_apps);
                main_running = false;
                break;
            default:
                break;
            }
        }
        Sleep(1000);
    }
    counter_running = false;
    WaitForSingleObject(hThread, INFINITE);
    CloseHandle(hThread);
    return 0;
}
