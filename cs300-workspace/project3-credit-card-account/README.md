# CS 300 - Project 3: Credit Card Account ADT

## Folder layout

```
project3-credit-card-account/
├── CMakeLists.txt
├── src/
│   ├── CMakeLists.txt
│   ├── Transaction.h
│   ├── Transaction.cpp
│   ├── CreditCardAccount.h
│   ├── CreditCardAccount.cpp
│   └── main.cpp
├── tests/
│   ├── CMakeLists.txt
│   └── CreditCardAccountTest.cpp
├── project3_output.txt
└── README.md
```

## Build and run

Open a terminal in this project's root directory

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Run the application and full test output directly:

- **Linux:** `./build/src/project3_app` and `./build/tests/project3_tests`
- **Windows (Visual Studio or Ninja):** `build\\src\\Debug\\project3_app.exe` and
  `build\\tests\\Debug\\project3_tests.exe` (Visual Studio multi-config), or
  `build\\src\\project3_app.exe` and `build\\tests\\project3_tests.exe` (Ninja).

The included `project3_output.txt` records the actual demo and test runs.
The test executable depends only on the C++ standard library: **GoogleTest is
not required**, which avoids an unavailable test-library link error.

## ADT design and contracts

- **Customer and account identifiers:** Client-provided strings. Nonempty and
  not whitespace-only. Keeping the account number as a string preserves leading
  zeros and punctuation.
- **Transaction:** A `Transaction::Type` enum (`Purchase` or `Credit`) and a
  strictly positive finite `double` amount. Invalid enum values and amounts
  (zero, negative, NaN, infinity) throw `std::invalid_argument`.
- **Representation:** An owned singly linked list of transaction nodes.
  `head_ == nullptr` means no transactions; nodes are inserted at the head in
  O(1). Their order is not part of the ADT contract.
- **purchase(amount):** Records a purchase. Balance increases by `amount`.
- **credit(amount):** Records a credit. Balance decreases by `amount`. Credits
  may make the account balance negative (customer is owed a credit).
- **getBalance():** Outstanding charges: sum of purchases minus sum of credits.
  Returns 0 for an empty account. If the resulting value exceeds the finite
  range of `double`, throws `std::overflow_error` rather than returning infinity.
- **getTransactions():** Returns independent transaction *values* in a
  `std::vector<Transaction>`. Client modifications to this vector cannot change
  the account's linked list.
- **Average purchase:** Calculated in `main()` by examining transactions, adding
  only purchases, and dividing by their count. When no purchases exist, the
  demonstration convention is an average of 0.00 (avoids division by zero).
- **Rule of Three:** A destructor deletes every node; a copy constructor creates
  a separate node for every source node; copy assignment uses copy-and-swap to
  correctly handle self-assignment, existing nodes, and failed allocations.

Complexity (n = transaction count): purchase/credit O(1) time; balance and
getTransactions O(n) time; copy O(n) time; destruction O(n) time. Stored node
space is O(n); getTransactions additionally constructs a vector of O(n) space.
