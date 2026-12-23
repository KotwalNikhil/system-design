#include<iostream>
using namespace std;

// a responsibility can be processed by mutiple handlers, each can process, return and pass it to the next handler

// Order -> pricehandler -> riskhandler -> ordermanager

struct Order
{
    int orderId;
    float qty;
    float price;
};

// handler interface
struct IHandler
{
    IHandler* nextHandler{};
    void setHandler(IHandler* hand)
    {
        nextHandler = hand;
    }

    virtual bool execute(const Order& order) = 0;
    virtual ~IHandler() = default;
};


struct PriceHandler : public IHandler
{
    bool execute(const Order& order)
    {
        if(order.price<0)return false;

        if(nextHandler)
        {
            return nextHandler->execute(order);
        }
        return true;
    }
};

struct RiskHandler : public IHandler
{
    bool execute(const Order& order)
    {
        if(order.qty >= 1e7)return false;

        if(nextHandler)
        {
            return nextHandler->execute(order);
        }
        return true;
    }
};

//client
int main()
{
    Order order{1,1e7,1e7};
    PriceHandler ph;
    RiskHandler rh;

    ph.setHandler(&rh);

    bool isOrderValid = ph.execute(order);
    if(isOrderValid)cout<<"Order is valid\n";
    else cout<<"Order is not valid\n";
}