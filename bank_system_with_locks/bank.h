#ifndef BANK_H
#define BANK_H

#include <stdbool.h>
#include <stddef.h>

// Opaque bank definition implemented by the student.
typedef struct bank bank_t;

// Create a bank with n accounts, each starting at balance 0.
bank_t *bank_new(size_t n);

// Free all resources associated with the bank and wake any waiting threads.
void bank_free(bank_t *bank);

// Add amt Slugbucks to account id. id is assumed to be valid.
void deposit(bank_t *bank, int id, int amt);

// Remove amt from account id if sufficient funds exist.
// Returns true on success, false if the withdrawal could not be completed.
_Bool withdraw(bank_t *bank, int id, int amt);

// Return the current balance of account id.
int check_balance(bank_t *bank, int id);

// Transfer amt from src to dst if src has sufficient funds.
// If there are insufficient funds, make no changes.
void transfer(bank_t *bank, int src, int dst, int amt);

// Block until alert_fxn(check_balance(bank, id)) returns true or bank_free is called.
// Returns true if the predicate became true, false if bank_free caused the wakeup.
_Bool wait_balance(bank_t *bank, int id, _Bool (*alert_fxn)(int));

#endif // BANK_H
