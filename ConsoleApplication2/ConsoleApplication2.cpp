#include <iostream>
#include <string>
#include <stdexcept>
#include <fstream>
#include <cctype>

int toInt(const std::string& s) {
    if (s.empty()) throw std::invalid_argument("Порожній рядок");
    for (size_t i = 0; i < s.size(); ++i) {
        if (!std::isdigit((unsigned char)s[i]) && !(i == 0 && s[i] == '-'))
            throw std::invalid_argument("Рядок не є числом");
    }
    return std::stoi(s);
}

void process() {
    try {
        throw std::runtime_error("Приклад помилки");
    }
    catch (const std::exception& e) {
        std::ofstream f("error_log.txt", std::ios::app);
        f << e.what() << std::endl;
        throw;
    }
}

void checkPassword(const std::string& p) {
    if (p.size() < 8) throw std::invalid_argument("Пароль короткий");
    bool hasDigit = false;
    for (char c : p) if (std::isdigit((unsigned char)c)) { hasDigit = true; break; }
    if (!hasDigit) throw std::invalid_argument("Немає цифри");
}

class AgeException : public std::exception {
    int age;
    std::string msg;
public:
    explicit AgeException(int a) :age(a) { msg = "Вік " + std::to_string(age) + " занадто малий"; }
    const char* what() const noexcept override { return msg.c_str(); }
};

void vote(const std::string& candidate, int age) {
    if (age < 18) throw AgeException(age);
    std::cout << "Ви проголосували за: " << candidate << std::endl;
}

int main() {
    try { std::cout << toInt("123") << std::endl; std::cout << toInt("abc") << std::endl; }
    catch (const std::exception& e) { std::cout << e.what() << std::endl; }
    try { process(); }
    catch (const std::exception& e) { std::cout << e.what() << std::endl; }
    try { checkPassword("pass123"); std::cout << "Пароль OK" << std::endl; }
    catch (const std::exception& e) { std::cout << e.what() << std::endl; }
    try { vote("Кандидат A", 16); }
    catch (const AgeException& e) { std::cout << e.what() << std::endl; }
    return 0;
}