#include <iomanip>
#include <iostream>
#include <list>
#include <map>
#include <string>
#include <utility>
#include <vector>
#include "unique_ptr.h"
class Tracer {
public:
    Tracer() : id_(next_id_++), name_("default") {
        log("default constructor");
    }

    explicit Tracer(std::string name) : id_(next_id_++), name_(std::move(name)) {
        log("value constructor");
    }

    Tracer(const Tracer& other) : id_(next_id_++), name_(other.name_ + "_copy") {
        log("copy constructor from #" + std::to_string(other.id_));
    }

    Tracer(Tracer&& other) noexcept : id_(next_id_++), name_(std::move(other.name_)) {
        log("move constructor from #" + std::to_string(other.id_));
        other.name_ = "moved-from";
    }

    Tracer& operator=(const Tracer& other) {
        if (this != &other) {
            name_ = other.name_ + "_copy_assigned";
        }
        log("copy assignment from #" + std::to_string(other.id_));
        return *this;
    }

    Tracer& operator=(Tracer&& other) noexcept {
        if (this != &other) {
            name_ = std::move(other.name_);
            other.name_ = "moved-from";
        }
        log("move assignment from #" + std::to_string(other.id_));
        return *this;
    }

    ~Tracer() {
        log("destructor");
    }

    int id() const {
        return id_;
    }

    const std::string& name() const {
        return name_;
    }

private:
    void log(const std::string& event) const {
        std::cout << std::left << std::setw(30) << event
                  << " | id=" << std::setw(2) << id_
                  << " | name=" << std::setw(18) << name_
                  << " | this=" << this << '\n';
    }

    inline static int next_id_ = 1;

    int id_;
    std::string name_;
};

void print_section(const std::string& title) {
    std::cout << "\n========== " << title << " ==========\n";
}

void observe_stack_lifetime() {
    print_section("stack object, copy, move");

    Tracer a("stack-a");
    Tracer b = a;
    Tracer c = std::move(a);

    b = c;
    c = Tracer("temporary-for-move-assignment");
}

void observe_vector_lifetime() {
    print_section("vector: reserve, push_back, emplace_back, reallocation");

    std::vector<Tracer> values;

    std::cout << "\n-- reserve(2): allocate raw memory, no Tracer objects yet --\n";
    values.reserve(2);

    std::cout << "\n-- emplace_back(\"v1\"): construct directly in vector storage --\n";
    values.emplace_back("v1");

    std::cout << "\n-- push_back(temp): create temporary, then move into vector --\n";
    values.push_back(Tracer("v2-temp"));

    std::cout << "\n-- emplace_back(\"v3\"): capacity is full, vector reallocates and moves old elements --\n";
    values.emplace_back("v3");

    std::cout << "\n-- erase(begin): remove first element, later elements may be move-assigned left --\n";
    values.erase(values.begin());

    std::cout << "\n-- leaving function: vector destroys remaining elements --\n";
}

void observe_list_lifetime() {
    print_section("list: node-based insert and erase");

    std::list<Tracer> values;

    std::cout << "\n-- emplace_back(\"l1\"): construct inside a list node --\n";
    values.emplace_back("l1");

    std::cout << "\n-- emplace_front(\"l0\"): construct another independent node --\n";
    values.emplace_front("l0");

    std::cout << "\n-- erase(second node): destroy that node's Tracer only --\n";
    auto second = std::next(values.begin());
    values.erase(second);

    std::cout << "\n-- leaving function: list destroys remaining nodes --\n";
}

void observe_map_lifetime() {
    print_section("map: key-value node construction");

    std::map<int, Tracer> values;

    std::cout << "\n-- try_emplace(1, \"m1\"): construct value in tree node if key is absent --\n";
    values.try_emplace(1, "m1");

    std::cout << "\n-- insert({2, Tracer(\"m2-temp\")}): temporary pair/value may be moved into tree --\n";
    values.insert({2, Tracer("m2-temp")});

    std::cout << "\n-- operator[](3): missing key creates a default Tracer value --\n";
    values[3];

    std::cout << "\n-- erase(2): destroy node with key 2 --\n";
    values.erase(2);

    std::cout << "\n-- leaving function: map destroys remaining tree nodes --\n";
}

int main() {
    // observe_stack_lifetime();
    // observe_vector_lifetime();
    // observe_list_lifetime();
    // observe_map_lifetime();

    UniquePtr<Tracer> p(new Tracer);
    UniquePtr<Tracer> q(std::move(p));
    q.reset(new Tracer);
    q.release();

    print_section("end of main");
    return 0;
}
