# 💰 Thread-Safe Wallet System (C++)

## 📌 Overview

This project is a **Thread-Safe Wallet Service** implemented in C++ that supports concurrent operations like creating users, crediting, debiting, and fetching balances. The system is designed to handle **multiple threads accessing and modifying shared data safely**, preventing race conditions and ensuring data consistency.

---

## 🚀 Features

* ✅ Create user with initial balance
* ✅ Get current balance
* ✅ Credit amount to wallet
* ✅ Debit amount with insufficient balance check
* ✅ Thread-safe operations using **mutex & lock_guard**
* ✅ Supports concurrent access with multiple threads
* ✅ O(1) average time complexity using hash maps

---

## 🧠 Key Concepts Used

* Multithreading (`std::thread`)
* Synchronization (`std::mutex`, `std::lock_guard`)
* Race condition handling
* Critical section protection
* Fine-grained locking (per-user mutex)
* Efficient data structures (`unordered_map`)

---

## ⚙️ Design Approach

* Each user has:

  * A balance
  * A dedicated mutex lock
* A global mutex is used during user creation to prevent duplicate entries
* Per-user locking ensures:

  * Better scalability
  * Reduced contention
* All critical operations (credit/debit/getBalance) are protected using locks

---

## 🧪 Example Scenario

```cpp
createUser("u1", 100)

Thread-1 → debit(50)
Thread-2 → debit(70)
```

✔ Only one transaction succeeds
✔ System maintains correct final balance

---

## 🏗️ Architecture

```
Client Threads
     ↓
Wallet Service
     ↓
[unordered_map<string, int>] → Balance Storage
[unordered_map<string, mutex>] → Per-user Locks
```

---

## ⚡ How to Run

### 🔹 Compile

```bash
g++ -std=c++17 -pthread Wallet_System.cpp -o wallet
```

### 🔹 Run

```bash
./wallet
```

---

## 📊 Output Example

```
Thread1: Debit 50 success
Thread2: Failed
Final Balance: 50
```

---

## 🔥 Challenges Solved

* Prevented race conditions in concurrent updates
* Ensured atomicity of debit operation
* Avoided global locking for better performance
* Handled synchronization efficiently

---

## 🏆 Learnings

* Deep understanding of **mutex and thread synchronization**
* Importance of **critical sections in concurrent systems**
* Designing scalable and safe backend services

---

## 🚀 Future Improvements

* Use `shared_mutex` for read-heavy optimization
* Add persistent storage (database integration)
* Implement distributed locking (Redis)
* Build REST API layer

---

## 👨‍💻 Author

* Yash Khandelwal
