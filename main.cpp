#include "Chat.h"
#include <iostream>

int main() {
    setlocale(LC_ALL, "Russian");
    Chat chat;

    chat.reg((char*)"alice", (char*)"mypassword", 10);
    chat.reg((char*)"bob", (char*)"12345", 5);
    chat.reg((char*)"charlie", (char*)"qwerty", 6);

    std::cout << "Проверка логина:"<<endl;

    if (chat.login((char*)"alice", (char*)"mypassword", 10))
        std::cout << "Успешный вход: alice" << endl;
    else
        std::cout << "Ошибка входа: alice" << endl;

    if (chat.login((char*)"bob", (char*)"wrong", 5))
        std::cout << "Успешный вход: bob" << endl;
    else
        std::cout << "Ошибка входа: bob" << endl;

    if (chat.login((char*)"charlie", (char*)"qwerty", 6))
        std::cout << "Успешный вход: charlie" << endl;
    else
        std::cout << "Ошибка входа: charlie" << endl;

    return 0;
}


