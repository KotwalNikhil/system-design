#include <concepts>
#include <cstdint>
#include <iostream>
#include <variant>

struct Book {
    std::int64_t bid;
    std::int64_t ask;
};

template <class S>
concept PricingStrategy = requires(S s, const Book& b) {
    { s.buy_price(b) } noexcept -> std::same_as<std::int64_t>;
};

struct ActiveStrategy {
    std::int64_t buy_price(const Book& b) noexcept { return b.ask; }
};

struct PassiveStrategy {
    std::int64_t buy_price(const Book& b) noexcept { return b.bid; }
};

template <PricingStrategy... S>
class ExecutionEngine {
public:
    template <PricingStrategy T>
    void set_strategy(T s) noexcept { strategy_ = s; }   // runtime switch

    std::int64_t execute(const Book& b) noexcept {
        return std::visit([&](auto& s) noexcept { return s.buy_price(b); },
                          strategy_);
    }

private:
    std::variant<S...> strategy_;   // holds one strategy at a time
};

int main() {
    const Book book{235, 890};
    ExecutionEngine<ActiveStrategy, PassiveStrategy> engine;

    std::cout << engine.execute(book) << '\n';   // 890

    engine.set_strategy(PassiveStrategy{});
    std::cout << engine.execute(book) << '\n';   // 235
}