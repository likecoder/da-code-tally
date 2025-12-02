// Complex C++ Test File
#include <iostream>
#include <map>
#include <string>

/*
 * Multi-line comment
 * with /* nested comment */ inside
 * This tests the comment parser
 */

void complexFunction(int a, /* parameter comment */ int b) {
    // Simple comment
    if (a > b) {
        std::cout << "a is greater than b" << std::endl;
    } else if (a < b) {
        std::cout << "a is less than b" << std::endl;
    } else {
        std::cout << "a is equal to b" << std::endl;
    }
    
    /*
     * Comment block
     * that includes
     * multiple lines
     */
}

int main() {
    // Comment with trailing whitespace      
    complexFunction(10, 20);
    
    // Another test case
    complexFunction(20, 10);
    
    // Test case with equal values
    complexFunction(15, 15);
    
    return 0;
}
