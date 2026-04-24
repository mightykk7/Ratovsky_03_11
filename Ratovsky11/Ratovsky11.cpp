// Ratovsky11.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <Windows.h>

volatile int balance = 1000;
int operation = 0;
CRITICAL_SECTION cs;
DWORD WINAPI PlusThread(LPVOID) {
    while (operation < 100) {
        EnterCriticalSection(&cs);
        operation++;
        balance += 500;
        std::cout << "Баланс: " << balance << " | Пополнено на 500 " << "| Операция №" << operation << std::endl;
        LeaveCriticalSection(&cs);
        Sleep(400);
    }
    return 0;
}
DWORD WINAPI MinusThread(LPVOID) {
    while (operation < 100) {
        EnterCriticalSection(&cs);
        if (balance > 0) {
            operation++;
            balance -= 500;
            std::cout << "Баланс: " << balance << " | Снято 500 " << "| Операция №" << operation << std::endl;
            
        }
        else {
            std::cout << "Баланс: " << balance << " | Недостаточно средств " << std::endl;
        }
        LeaveCriticalSection(&cs);
        Sleep(500);
    }
    return 0;
}
int main()
{
    setlocale(0, "rus");
    InitializeCriticalSection(&cs);
    std::cout << "Текущий баланс " << balance << std::endl;
    Sleep(1000);
    HANDLE hPlus = CreateThread(NULL, 0, PlusThread, NULL, 0, NULL);
    if (hPlus == NULL) {
        std::cout << "Ошибка: поток не создан";
        return GetLastError();
    }
    HANDLE hMinus = CreateThread(NULL, 0, MinusThread, NULL, 0, NULL);
    if (hMinus == NULL) {
        std::cout << "Ошибка: поток не создан";
        return GetLastError();
    }
    WaitForSingleObject(hPlus,INFINITE);
    WaitForSingleObject(hMinus, INFINITE);
    std::cout << "100 операций с балансом выполнены";
    DeleteCriticalSection(&cs);
    CloseHandle(hPlus);
    CloseHandle(hMinus);
    return 0;
}