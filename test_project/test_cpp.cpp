// C++ Test File
#include <iostream>
#include <vector>
#include <string>

/**
 * This is a multi-line comment
 * that spans multiple lines
 * with multiple asterisks
 */
void greet(const std::string& name) {
    // Single line comment
    std::cout << "Hello, " << name << "!" << std::endl;
}

// Function with trailing comment
int add(int a, int b) { // Inline comment
    return a + b; // Return result
}

int main() {
    std::vector<int> numbers = {1, 2, 3, 4, 5};
    
    for (int num : numbers) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    
    greet("World");
    std::cout << "1 + 2 = " << add(1, 2) << std::endl;
    
    return 0;
}
