#include <iostream>
using namespace std;

struct Order
{
    int qty;
};

// strategy interface
class IExecutionStrategy {
public:
    virtual void execute(Order& order) = 0;

    virtual ~IExecutionStrategy() = default;
};


// concrete strategy
class MarketExecution : public IExecutionStrategy {
public:
    void execute(Order& order) override {
        std::cout << "Executing order at market price\n";
    }
};

class TWAPExecution : public IExecutionStrategy {
public:
    void execute(Order& order) override {
        std::cout << "Executing order using TWAP\n";
    }
};

class VWAPExecution : public IExecutionStrategy {
public:
    void execute(Order& order) override {
        std::cout << "Executing order using VWAP\n";
    }
};


// context
class ExecutionEngine {
private:
    IExecutionStrategy* strategy;

public:
    explicit ExecutionEngine(IExecutionStrategy* s)
        : strategy(s) {}

    void setStrategy(IExecutionStrategy* s) {
        strategy = s;
    }

    void executeOrder(Order& order) {
        strategy->execute(order);
    }
};


// client code
int main() {
    MarketExecution market;
    TWAPExecution twap;

    ExecutionEngine engine(&market);

    Order order;

    engine.executeOrder(order);

    engine.setStrategy(&twap);

    engine.executeOrder(order);
}