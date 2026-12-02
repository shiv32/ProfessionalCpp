#include <iostream>
#include <string>

class Test
{
public:
    Test(double value)
    {
        data = value;
        std::cout << "double constructor: " << data << '\n';
    }

    // WRONG: creates a temporary object
    Test(const std::string &value)
    {
        Test(std::stod(value));
        std::cout << "string constructor: data = " << data << '\n';
    }

    // CORRECT: delegates to Test(double)
    // Test(const std::string &value): Test(std::stod(value))
    // {
    //     std::cout << "string constructor: data = " << data << '\n';
    // }

private:
    double data = 0;
};

int main()
{
    system("clear && printf '\e[3J'"); // clean the terminal before output in linux

    Test t("123.45");
}
