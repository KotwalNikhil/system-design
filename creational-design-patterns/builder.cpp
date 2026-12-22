#include <iostream>
#include <string>
using namespace std;

// step by step object creation of a complex object with lots of optional fields, e.g. FIX message

//here constr would have alots of params subtle bug to mix them up, we use OrderBuilder here
class Order {
public:
    std::string symbol;
    int quantity{};
    double price{};
    std::string orderType;
    std::string side;
    std::string timeInForce;
    std::string exchange;

    void display() const {
        std::cout << symbol << " "
                  << quantity << " "
                  << price << " "
                  << orderType << " "
                  << side << " "
                  << timeInForce << " "
                  << exchange << '\n';
    }
};

class OrderBuilder
{
    Order order;
public:
    OrderBuilder& setSymbol(const string& sym)
    {
        order.symbol = sym;
        return *this; // for method chaining like operator << does
    }

    OrderBuilder& setQuantity(int quantity) {
        order.quantity = quantity;
        return *this;
    }

    OrderBuilder& setPrice(double price) {
        order.price = price;
        return *this;
    }

    OrderBuilder& setOrderType(const std::string& type) {
        order.orderType = type;
        return *this;
    }

    OrderBuilder& setSide(const std::string& side) {
        order.side = side;
        return *this;
    }

    OrderBuilder& setTimeInForce(const std::string& tif) {
        order.timeInForce = tif;
        return *this;
    }

    OrderBuilder& setExchange(const std::string& exchange) {
        order.exchange = exchange;
        return *this;
    }

    Order build() {
        // use flags to check in final build before returnign if the mandatory fields have been initialized
        return order;
    }
};

int main()
{
    Order order = OrderBuilder()
                    .setSymbol("FUT")
                    .setExchange("NSE")
                    .setSide("BUY")
                    .setQuantity(1000.99)
                    .build();

    order.display();
}