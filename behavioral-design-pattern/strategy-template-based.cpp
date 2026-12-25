#include<cstdint>
#include<concepts>
#include<iostream>
#include<type_traits>
/*
Implemented: static strategy design pattern
"The core of Strategy pattern is a family of interchangeable algorithms, 
separated from the code that uses them. With templates they're interchangeable at compile time. 
If the requirement is to switch at runtime, I'd use std::variant or virtual functions."

*/
struct Book
{
    int64_t bid;
    int64_t ask;
};

// type of strategy interface
template<typename Strategy>
concept PricingStrategy = requires(Strategy s, const Book& book)
{
    {s.buy_price(book)} -> std::same_as<int64_t>;
};

//concrete strategy class
struct ActiveStrategy
{
    int64_t buy_price(const Book& book)
    {
        std::cout<<"applying Active strategy\n";
        return book.ask;
    }
};

struct PassiveStrategy
{
    int64_t buy_price(const Book& book)
    {
        std::cout<<"applying Passive strategy\n";
        return book.bid;
    }
};

template<PricingStrategy PS>
struct ExecutionEngine
{
    PS& strategy;
    ExecutionEngine(PS& ps) : strategy(ps) {}

    void execute(const Book& book)
    {
        int64_t price = strategy.buy_price(book);
        std::cout<<"Eecuting strat now at the price of "<<price<<std::endl;
    }
};
static_assert(PricingStrategy<ActiveStrategy>);
static_assert(PricingStrategy<PassiveStrategy>);

int main()
{
    Book book{235,890};
    ActiveStrategy as;
    ExecutionEngine engine(as);
    engine.execute(book);
}


