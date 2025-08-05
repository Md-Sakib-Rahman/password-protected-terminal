#ifndef AUTH_H
#define AUTH_H

void getMaskedPassword(char *password, int maxLen);
void encrypt(const char *password, char *output, char key);
int verifyPassword(const char *username, const char *password);
int userExists(const char *username);
void updatePassword(const char *username, const char *encrypted);
void forgotPassword();
void login();
void registerUser();
void startShell();

#endif
