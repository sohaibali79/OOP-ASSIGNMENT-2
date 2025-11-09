#include <iostream>
#include <string>
using namespace std;
class Employee {
private:
    string name;
    int id;
    float* salary;                // dynamically allocated → to show deep copy
    static int count;             // static member
    static const string company;  // const static company name
public:
    // Constructor using initializer list
    Employee(string name, int id, float sal)
        : name(name), id(id) {
        salary = new float(sal);
        count++;
    }
    // Copy constructor → deep copy
    Employee(const Employee& e) {
        name = e.name;
        id = e.id;
        salary = new float(*e.salary);   // deep copy

        cout << "[Copy Constructor Called]\n";
    }
    // Destructor
    ~Employee() {
        delete salary;
    }
    // Setter using this pointer
    void setSalary(float salary) {
        *(this->salary) = salary;
    }
    // Const function to display details
    void display() const {
        cout << "Company: " << company
            << "\nName: " << name
            << "\nID: " << id
            << "\nSalary: " << *salary
            << "\n-------------------\n";
    }
    // Static function to show total employees
    static void showCount() {
        cout << "Total Employees: " << count << endl;
    }
    // Function to demonstrate passing object and returning object
    Employee giveBonus(float bonus) const {
        Employee temp(*this);     // deep copy
        *(temp.salary) += bonus;
        return temp;              // returning object
    }
};
// Static member definitions
int Employee::count = 0;
const string Employee::company = "TechSolutions";
// Function that takes object by value (copy)
void printEmployee(Employee e) {
    cout << "Printing employee details (passed by value):\n";
    e.display();
}
int main() {
    cout << "Creating employee dynamically...\n";
    Employee* e1 = new Employee("Sohaib", 79, 70000);
    e1->display();
    // Demonstrate passing object
    printEmployee(*e1);
    // Returning object from a function
    Employee e2 = e1->giveBonus(5000);
    cout << "After bonus (returned object):\n";
    e2.display();
    // Demonstrate deep vs shallow copy
    cout << "Demonstrating deep copy:\n";
    Employee e3 = *e1;       // copy constructor called
    e1->setSalary(60000);    // modify original
    cout << "Original (after modification):\n";
    e1->display();
    cout << "Copy (should remain unchanged):\n";
    e3.display();
    // Show static count
    Employee::showCount();
    delete e1;   // free dynamic object
    return 0;
}
