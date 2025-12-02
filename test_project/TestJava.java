// Java Test File
import java.util.ArrayList;
import java.util.List;

/**
 * This is a Java class
 * with multi-line comment
 */
public class TestJava {
    // Class variable
    private List<String> items = new ArrayList<>();
    
    // Constructor
    public TestJava() {
        items.add("Item 1");
        items.add("Item 2");
        items.add("Item 3");
    }
    
    // Method with comment
    public void printItems() {
        for (String item : items) {
            System.out.println(item); // Print each item
        }
    }
    
    // Main method
    public static void main(String[] args) {
        TestJava test = new TestJava();
        test.printItems();
        
        // Another comment
        System.out.println("Hello from Java!");
    }
}
