#include <iostream>
#include <string>

// Simple test to verify basic functionality
int main() {
    // Test basic commands
    std::cout << "Testing basic commands..." << std::endl;

    // Test add_user (first user)
    std::cout << "add_user -c admin -u user1 -p pass123 -n 张三 -m user1@test.com -g 5" << std::endl;
    std::cout << "Expected: 0" << std::endl;

    // Test login
    std::cout << "login -u user1 -p pass123" << std::endl;
    std::cout << "Expected: 0" << std::endl;

    // Test query_profile
    std::cout << "query_profile -c user1 -u user1" << std::endl;
    std::cout << "Expected: user1 张三 user1@test.com 10" << std::endl;

    // Test add_train
    std::cout << "add_train -i HAPPY_TRAIN -n 3 -m 1000 -s 上院|中院|下院 -p 114|514 -x 19:19 -t 600|600 -o 5 -d 06-01|08-17 -y G" << std::endl;
    std::cout << "Expected: 0" << std::endl;

    // Test release_train
    std::cout << "release_train -i HAPPY_TRAIN" << std::endl;
    std::cout << "Expected: 0" << std::endl;

    // Test exit
    std::cout << "exit" << std::endl;
    std::cout << "Expected: bye" << std::endl;

    return 0;
}