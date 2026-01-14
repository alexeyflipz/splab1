#include <windows.h>
#include <iostream>

int main() {
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    DWORD exitCode = 0;

    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    char commandLine[] = "notepad.exe";

    std::cout << "Створюємо процес: " << commandLine << std::endl;

    if (!CreateProcessA(
        NULL, 
        commandLine,
        NULL,
        NULL,
        FALSE,
        0,
        NULL,
        NULL,
        &si,
        &pi 
    )) {
        std::cerr << "Помилка створення процесу. Код: " << GetLastError() << std::endl;
        return 1;
    }

    std::cout << "Процес створено! PID: " << pi.dwProcessId << std::endl;

    const DWORD TIME_LIMIT_MS = 10000;
    DWORD waitResult = WaitForSingleObject(pi.hProcess, TIME_LIMIT_MS);

    switch (waitResult) {
    case WAIT_OBJECT_0:
        if (GetExitCodeProcess(pi.hProcess, &exitCode)) {
            std::cout << "Процес завершився. Код виходу: " << exitCode << std::endl;
            if (exitCode == 0)
                std::cout << "Статус: Успішне завершення." << std::endl;
            else
                std::cout << "Статус: Помилка під час виконання." << std::endl;
        }
        else {
            std::cerr << "Не вдалося отримати код завершення. Помилка: " << GetLastError() << std::endl;
        }
        break;

    case WAIT_TIMEOUT:
        std::cout << "Процес працює довше 10 секунд. Завершуємо..." << std::endl;
        TerminateProcess(pi.hProcess, 1);
        std::cout << "Процес примусово завершено." << std::endl;
        break;

    default:
        std::cerr << "Помилка очікування процесу. Код: " << GetLastError() << std::endl;
        break;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    std::cout << "Роботу завершено." << std::endl;
    return 0;
}
