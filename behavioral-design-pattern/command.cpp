#include<iostream>
using namespace std;

//Receiver, Appliance in case of IOT example
class OrderManager {
public:
    void submitOrder(int orderId) {
        std::cout << "Submitting order: " << orderId << '\n';
    }

    void cancelOrder(int orderId) {
        std::cout << "Cancelling order: " << orderId << '\n';
    }
};

//cmd interface
class ICommand {
public:
    virtual void execute() = 0;
    virtual ~ICommand() = default;
};

// concrete cmd
class NewOrderCommand : public ICommand {
private:
    OrderManager& manager;
    int orderId;

public:
    NewOrderCommand(OrderManager& m, int id)
        : manager(m), orderId(id) {}

    void execute() override {
        manager.submitOrder(orderId);
    }
};

class CancelOrderCommand : public ICommand {
private:
    OrderManager& manager;
    int orderId;

public:
    CancelOrderCommand(OrderManager& m, int id)
        : manager(m), orderId(id) {}

    void execute() override {
        manager.cancelOrder(orderId);
    }
};

class CommandProcessor {
public:
    void process(ICommand& command) {
        command.execute();
    }
};


//client
int main() {
    OrderManager manager;
    CommandProcessor processor;

    NewOrderCommand newOrder(manager, 101);
    CancelOrderCommand cancelOrder(manager, 101);

    processor.process(newOrder);
    processor.process(cancelOrder);
}