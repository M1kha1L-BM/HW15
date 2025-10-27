#pragma once

#include "sha1.h"
#include <string.h>
#include <iostream>

#define TABLE_SIZE 23
#define LOGINLENGTH 10
#define A_CONST 0.6180339887

typedef unsigned int uint;

class Chat {
public:
    Chat();

    void reg(char _login[LOGINLENGTH], char _pass[], int pass_length);
    bool login(char _login[LOGINLENGTH], char _pass[], int pass_length);

private:
    struct AuthData {
        char login[LOGINLENGTH];
        uint* pass_sha1_hash;
        bool isOccupied;
        bool isDeleted;

        AuthData() {
            login[0] = '\0';
            pass_sha1_hash = nullptr;
            isOccupied = false;
            isDeleted = false;
        }

        ~AuthData() {
            if (pass_sha1_hash != nullptr)
                delete[] pass_sha1_hash;
        }
    };

    AuthData table[TABLE_SIZE];

    uint hashFunc(const char* key);
    int findSlot(const char* key);
};

