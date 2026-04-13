#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "bank.h"
#include <pthread.h>
#include <string.h>

// Structs

// Private NodeObj (AccountObj) type
typedef struct AccountObj {
    int amount;
    pthread_mutex_t m_account;
    pthread_cond_t cv;
} AccountObj;

// Private Node (Account) type
typedef struct AccountObj *Account;

// typedef struct Bank_t_Obj{
//     size_t user_total;
//     Account* accounts;
//     pthread_mutex_t m_bank;
//     // pthread_cond_t cv;
//     bool free_called;
// } Bank_t_Obj;

struct bank {
    size_t user_total;
    Account *accounts;
    pthread_mutex_t m_bank;
    // pthread_cond_t cv;
    bool free_called;
};

Account newAccount(void) {
    Account N = (Account) malloc(sizeof(AccountObj));
    if (N == NULL) {
        perror("malloc account");
    }
    N->amount = 0;
    int result;
    result = pthread_mutex_init(&(N->m_account), NULL);

    if (result != 0) {
        perror("initializing the lock");
    }

    result = pthread_cond_init(&(N->cv), NULL);
    if (result != 0) {
        perror("initializing the cv");
    }

    return N;
}

bank_t *bank_new(size_t n) {
    bank_t *new_b;
    // new_b = malloc(sizeof(Bank_t_Obj));
    new_b = malloc(sizeof(bank_t));
    new_b->user_total = n;
    // new_b->accounts = malloc((n + 1) * sizeof(Account));
    new_b->accounts = malloc((n + 1) * sizeof(Account));
    new_b->free_called = false;

    // for (size_t i = 1; i <= n; i++) {
    //     new_b->accounts[i] = newAccount();
    //     // new_b->accounts[i]->m
    // }

    for (size_t i = 0; i < n; i++) {
        new_b->accounts[i] = newAccount();
        // new_b->accounts[i]->m
    }

    int result;
    result = pthread_mutex_init(&(new_b->m_bank), NULL);
    if (result != 0) {
        perror("initializing the lock");
    }

    return new_b;
}

void bank_free(bank_t *bank) {
    if (!bank) {
        return;
    }

    pthread_mutex_lock(&bank->m_bank);
    bank->free_called = true;

    for (size_t i = 0; i < bank->user_total; i++) {

        pthread_mutex_lock(&(bank->accounts[i]->m_account));
        pthread_cond_broadcast(&(bank->accounts[i]->cv));
        pthread_mutex_unlock(&(bank->accounts[i]->m_account));

        pthread_mutex_destroy(&(bank->accounts[i]->m_account));
        pthread_cond_destroy(&(bank->accounts[i]->cv));
        free((bank->accounts)[i]);
    }

    free(bank->accounts);

    pthread_mutex_unlock(&bank->m_bank);
    pthread_mutex_destroy(&bank->m_bank);
    free(bank);
}

void deposit(bank_t *bank, int id, int amt) {
    pthread_mutex_lock(&(bank->accounts[id]->m_account));
    if (amt >= 0) {
        bank->accounts[id]->amount += amt;

        pthread_cond_broadcast(&(bank->accounts[id]->cv));
        // pthread_mutex_unlock(&(bank->accounts[id]->m_account));
        // return;
    }
    pthread_mutex_unlock(&(bank->accounts[id]->m_account));
}

_Bool withdraw(bank_t *bank, int id, int amt) {
    pthread_mutex_lock(&(bank->accounts[id]->m_account));

    if (bank->accounts[id]->amount >= amt) {
        bank->accounts[id]->amount -= amt;

        pthread_cond_broadcast(&(bank->accounts[id]->cv));
        pthread_mutex_unlock(&(bank->accounts[id]->m_account));
        // return true;
        return 1;
    }

    pthread_mutex_unlock(&(bank->accounts[id]->m_account));
    // return false;
    return 0;
}

int check_balance(bank_t *bank, int id) {
    pthread_mutex_lock(&(bank->accounts[id]->m_account));
    int balance = bank->accounts[id]->amount;
    pthread_mutex_unlock(&(bank->accounts[id]->m_account));
    return balance;
}

void transfer(bank_t *bank, int src, int dst, int amt) {
    if (src == dst || amt <= 0) {
        return;
    }

    int first, second;
    if (src < dst) {
        first = src;
        second = dst;
    } else {
        first = dst;
        second = src;
    }

    pthread_mutex_lock(&(bank->accounts[first]->m_account));
    pthread_mutex_lock(&(bank->accounts[second]->m_account));

    if (bank->accounts[src]->amount >= amt) {
        bank->accounts[src]->amount -= amt;
        bank->accounts[dst]->amount += amt;

        pthread_cond_broadcast(&(bank->accounts[src]->cv));
        pthread_cond_broadcast(&(bank->accounts[dst]->cv));

        // pthread_mutex_unlock(&(bank->accounts[second]->m_account));
        // pthread_mutex_unlock(&(bank->accounts[first]->m_account));
        // return;
    }

    pthread_mutex_unlock(&(bank->accounts[second]->m_account));
    pthread_mutex_unlock(&(bank->accounts[first]->m_account));
}

_Bool wait_balance(bank_t *bank, int id, _Bool (*alert_fxn)(int)) {
    pthread_mutex_lock(&(bank->accounts[id]->m_account));

    // pthread_cond_t cv = bank->accounts[id]->cv;
    // pthread_mutex_t m = bank->accounts[id]->m_account;
    while (true) {
        int balance = bank->accounts[id]->amount;
        _Bool alert = alert_fxn(balance);

        if (!alert) {
            pthread_cond_wait(&bank->accounts[id]->cv, &bank->accounts[id]->m_account);
            balance = bank->accounts[id]->amount;
            alert = alert_fxn(balance);
        }

        if (bank->free_called) {
            pthread_mutex_unlock(&(bank->accounts[id]->m_account));
            // return false;
            return 0;
        }

        if (alert) {
            break;
        }
    }
    pthread_mutex_unlock(&(bank->accounts[id]->m_account));
    // return true;
    return 1;

    // int balance = bank->accounts[id]->amount;
    // bool rt = alert_fxn(balance);

    // pthread_mutex_unlock(&(bank->accounts[id]->m_account));
    // return false;
}
