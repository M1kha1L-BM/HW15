#include "Chat.h"

Chat::Chat() {}

// Метод умножения
uint Chat::hashFunc(const char* key) {
    unsigned long sum = 0;
    for (int i = 0; key[i] != '\0'; i++)
        sum = sum * 31 + (unsigned char)key[i];
    double frac = (sum * A_CONST) - (int)(sum * A_CONST);
    return (uint)(TABLE_SIZE * frac);
}

// Поиск свободного или совпадающего слота (квадратичное пробирование)
int Chat::findSlot(const char* key) {
    uint hash = hashFunc(key);
    int i = 0;
    int idx;
    while (i < TABLE_SIZE) {
        idx = (hash + i * i) % TABLE_SIZE;
        if (!table[idx].isOccupied || !strcmp(table[idx].login, key))
            return idx;
        i++;
    }
    return -1;
}

void Chat::reg(char _login[LOGINLENGTH], char _pass[], int pass_length) {
    int idx = findSlot(_login);
    if (idx == -1) {
        std::cout << "Таблица переполнена!"<<endl;
        return;
    }

    if (table[idx].isOccupied && !strcmp(table[idx].login, _login)) {
        std::cout << "Пользователь уже существует!" << endl;
        return;
    }

    table[idx].pass_sha1_hash = sha1(_pass, pass_length);
    strcpy_s(table[idx].login, _login);
    table[idx].isOccupied = true;
    table[idx].isDeleted = false;
    std::cout << "Пользователь " << _login << " зарегистрирован." << endl;
}

bool Chat::login(char _login[LOGINLENGTH], char _pass[], int pass_length) {
    uint hash = hashFunc(_login);

    for (int i = 0; i < TABLE_SIZE; i++) {
        int idx = (hash + i * i) % TABLE_SIZE;
        if (!table[idx].isOccupied && !table[idx].isDeleted)
            return false;

        if (table[idx].isOccupied && !strcmp(table[idx].login, _login)) {
            uint* digest = sha1(_pass, pass_length);
            bool cmp = !memcmp(table[idx].pass_sha1_hash, digest, SHA1HASHLENGTHBYTES);
            delete[] digest;
            return cmp;
        }
    }
    return false;
}