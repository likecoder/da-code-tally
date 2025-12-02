#!/usr/bin/env python3
"""Python Test File

This is a multi-line docstring comment
that spans multiple lines
"""

# Single line comment
print("Hello, World!")

# Another comment
for i in range(5):
    print(f"Number: {i}")  # Inline comment

# Function definition
def factorial(n):
    """Calculate factorial"""
    if n == 0:
        return 1
    return n * factorial(n - 1)

# Testing the function
result = factorial(5)
print(f"Factorial of 5: {result}")

# Empty line above
x = 10
print(x)
