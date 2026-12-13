#include <iostream>
#include <memory>
#include <string>
#include <utility>

struct Animal {
    explicit Animal(std::string name) : name_{std::move(name)} {}
    virtual ~Animal() = default;

    virtual Animal* clone() const = 0;
    virtual std::string sound() const = 0;

    const std::string& name() const { return name_; }

private:
    std::string name_;
};

struct Dog : Animal {
    using Animal::Animal;
    Dog* clone() const override { return new Dog(*this); }
    std::string sound() const override { return "Woof"; }
};

struct Cat : Animal {
    using Animal::Animal;
    Cat* clone() const override { return new Cat(*this); }
    std::string sound() const override { return "Meow"; }
};

int main() {
    int n = 0;
    if (!(std::cin >> n)) return 0;

    for (int i = 0; i < n; ++i) {
        std::string kind, name;
        std::cin >> kind >> name;

        std::unique_ptr<Animal> original;
        if (kind == "Dog") original = std::make_unique<Dog>(name);
        else original = std::make_unique<Cat>(name);

        std::unique_ptr<Animal> copy{original->clone()};
        std::cout << copy->name() << ' ' << copy->sound() << '\n';
    }
    return 0;
}
