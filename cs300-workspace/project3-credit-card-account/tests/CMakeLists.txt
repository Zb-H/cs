# Tests use only standard C++: no GoogleTest installation or network needed.
add_executable(project3_tests CreditCardAccountTest.cpp)
target_link_libraries(project3_tests PRIVATE project3_credit_card_account)

add_test(NAME CreditCardAccountTests COMMAND project3_tests)
