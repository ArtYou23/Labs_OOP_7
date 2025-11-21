#include <iostream>
#include <string>
#include "queue.h"
#include "fixed_buffer.h"

struct Person {
    std::string name;
    int age;
    
    Person(const std::string& n = "", int a = 0) : name(n), age(a) {}
    
    friend std::ostream& operator<<(std::ostream& os, const Person& p) {
        return os << "Person{name: " << p.name << ", age: " << p.age << "}";
    }
};

void demonstrate_int_queue() {
    std::cout << "=== Демонстрация Queue<int> ===" << std::endl;
    
    fixed_buffer buffer(1024);
    
    Queue<int> queue(&buffer);
    
    for (int i = 1; i <= 5; ++i) {
        queue.push(i * 10);
        std::cout << "Добавлен: " << i * 10 << std::endl;
    }
    
    std::cout << "Содержимое через итератор: ";
    for (auto it = queue.begin(); it != queue.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
    
    std::cout << "Содержимое через range-based for: ";
    for (const auto& item : queue) {
        std::cout << item << " ";
    }
    std::cout << std::endl;
    
    while (!queue.empty()) {
        std::cout << "Удален из начала: " << queue.front() << std::endl;
        queue.pop();
    }
}

void demonstrate_person_queue() {
    std::cout << "\n=== Демонстрация Queue<Person> ===" << std::endl;
    
    fixed_buffer buffer(2048); 
    Queue<Person> queue(&buffer);
    
    queue.push(Person("Alice", 25));
    queue.push(Person("Bob", 30));
    queue.push(Person("Charlie", 35));
    
    std::cout << "Содержимое очереди:" << std::endl;
    for (const auto& person : queue) {
        std::cout << "  " << person << std::endl;
    }
    
    std::cout << "Первый в очереди: " << queue.front() << std::endl;
    
    queue.pop();
    std::cout << "После удаления первого:" << std::endl;
    for (const auto& person : queue) {
        std::cout << "  " << person << std::endl;
    }
}

void test_memory_reuse() {
    std::cout << "\n=== Тест переиспользования памяти ===" << std::endl;
    
    fixed_buffer buffer(512);
    Queue<int> queue(&buffer);
    
    for (int i = 0; i < 3; ++i) {
        std::cout << "Цикл " << i + 1 << ":" << std::endl;
        
        queue.push(100 + i);
        queue.push(200 + i);
        
        std::cout << "  Содержимое: ";
        for (const auto& item : queue) {
            std::cout << item << " ";
        }
        std::cout << std::endl;
        
        queue.pop();
        queue.pop();
    }
}

int main() {
    try {
        demonstrate_int_queue();
        demonstrate_person_queue();
        test_memory_reuse();
        
        std::cout << "\nВсе тесты пройдены успешно!" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}

/*

*/