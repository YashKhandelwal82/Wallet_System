#include<iostream>
#include<string>
#include<unordered_map>
#include<thread>
#include<mutex>
using namespace std;

class WalletService {
private:
    unordered_map<string, int> balance;
    unordered_map<string, mutex> userLocks;
    mutex globalLock;

public:

    void createUser(const string& userId, int initialBalance) {
        lock_guard<mutex> lock(globalLock);

        if (balance.find(userId) != balance.end()) {
            cout << "User already exists\n";
            return;
        }

        balance[userId] = initialBalance;
        userLocks[userId]; 
    }

    int getBalance(const string& userId) {
        lock_guard<mutex> lock(userLocks.at(userId));
        return balance[userId];
    }

    void credit(const string& userId, int amount) {
        lock_guard<mutex> lock(userLocks.at(userId));
        balance[userId] += amount;
    }

    bool debit(const string& userId, int amount) {
        lock_guard<mutex> lock(userLocks.at(userId));

        if (balance[userId] < amount) {
            return false;
        }

        balance[userId] -= amount;
        return true;
    }
};

int main(){
    WalletService wallet;

   wallet.createUser(string("u1"), 100); 

    thread t1([&]() {
        if (wallet.debit("u1", 50))
            cout << "Thread1: Debit 50 success\n";
        else
            cout << "Thread1: Failed\n";
    });

    thread t2([&]() {
        if (wallet.debit("u1", 70))
            cout << "Thread2: Debit 70 success\n";
        else
            cout << "Thread2: Failed\n";
    });

    t1.join();
    t2.join();

    cout << "Final Balance: " << wallet.getBalance("u1") << endl;

    return 0;
}