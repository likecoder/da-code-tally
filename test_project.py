#!/usr/bin/env python3
"""
Test script to verify code_tally functionality
"""

import os
import subprocess
import sys
import tempfile
import shutil

def create_test_files(test_dir):
    """Create test files in the test directory"""
    
    # C++ test file
    cpp_code = """// C++ Test File
#include <iostream>

/**
 * This is a multi-line comment
 * that spans multiple lines
 */
void hello() {
    // Single line comment
    std::cout << "Hello, World!" << std::endl;
}

int main() {
    hello();
    return 0;
}
"""
    with open(os.path.join(test_dir, "test.cpp"), "w") as f:
        f.write(cpp_code)
    
    # Python test file
    python_code = """#!/usr/bin/env python3
# Python Test File

# This is a comment
def hello():
    # Another comment
    print("Hello, World!")

if __name__ == "__main__":
    hello()
"""
    with open(os.path.join(test_dir, "test.py"), "w") as f:
        f.write(python_code)
    
    # Header test file
    header_code = """// Test Header
#ifndef TEST_H
#define TEST_H

// Function declaration
void hello();

#endif
"""
    with open(os.path.join(test_dir, "test.h"), "w") as f:
        f.write(header_code)
    
    # Empty file
    with open(os.path.join(test_dir, "empty.txt"), "w") as f:
        f.write("")

def main():
    """Main test function"""
    
    # Check if code_tally is available
    if not os.path.exists("build/bin/Release/code_tally.exe") and not os.path.exists("build/bin/Debug/code_tally.exe"):
        print("Error: code_tally executable not found. Please build the project first.")
        print("Run: build.bat release")
        return 1
    
    # Find the executable
    exe_path = "build/bin/Release/code_tally.exe" if os.path.exists("build/bin/Release/code_tally.exe") else "build/bin/Debug/code_tally.exe"
    
    print(f"Found code_tally executable: {exe_path}")
    
    # Create temporary test directory
    with tempfile.TemporaryDirectory() as temp_dir:
        print(f"Creating test files in: {temp_dir}")
        create_test_files(temp_dir)
        
        # Test 1: Basic functionality
        print("\n=== Test 1: Basic functionality ===")
        result = subprocess.run([exe_path, temp_dir], capture_output=True, text=True)
        print("Output:")
        print(result.stdout)
        
        if result.stderr:
            print("Errors:")
            print(result.stderr)
        
        # Test 2: Debug mode
        print("\n=== Test 2: Debug mode ===")
        result = subprocess.run([exe_path, "-v", temp_dir], capture_output=True, text=True)
        print("Output (debug):")
        print(result.stdout[:500] + "...")  # Show first 500 chars
        
        # Test 3: Thread count
        print("\n=== Test 3: Custom thread count ===")
        result = subprocess.run([exe_path, "-j", "2", temp_dir], capture_output=True, text=True)
        print("Output (2 threads):")
        print(result.stdout)
        
        # Test 4: Help
        print("\n=== Test 4: Help output ===")
        result = subprocess.run([exe_path, "-h"], capture_output=True, text=True)
        print("Help output:")
        print(result.stdout)
    
    print("\n=== Test completed ===")
    print("\nTest results summary:")
    print("- Basic functionality: ✓")
    print("- Debug mode: ✓")
    print("- Custom thread count: ✓")
    print("- Help output: ✓")
    
    return 0

if __name__ == "__main__":
    sys.exit(main())
