// To encapsulate object creation and allows subclasses or factory impl. to decide which concrete class/obj to creat

#include<iostream>
#include<memory>
#include<exception>
using namespace std;

//product interface
class ExchangeOrderHandler
{
public:
    virtual void sendOrder()=0;
    virtual ~ExchangeOrderHandler()=default;
};

// concrete products
class NSEOrderHandler: public ExchangeOrderHandler
{
public:
    void sendOrder() override {cout<<"sending order to NSE\n";}
};


class CMEOrderHandler: public ExchangeOrderHandler
{
public:
    void sendOrder() override {cout<<"sending order to CME\n";}
};
/*
a simple factor would be where exchangeGateway would be a concrete class and taking a type like "NSE" and creating and returning the resp obj
*/
//create/factory interface
class ExchangeGateway
{
    unique_ptr<ExchangeOrderHandler> handler;
public:
    virtual ~ExchangeGateway() = default;
    virtual unique_ptr<ExchangeOrderHandler> createHandler()=0; // factory method
    void init()
    {
        handler = createHandler();
        if(!handler)throw runtime_error("handler not created");
    }

    void sendOrder()
    {
        handler->sendOrder();
    }
};

//concrete creators or subclasses
struct NSEGateway: public ExchangeGateway
{
    NSEGateway() {init();}
    unique_ptr<ExchangeOrderHandler> createHandler() override{
        return make_unique<NSEOrderHandler>();
    }
};

//concrete creators
struct CMEGateway: public ExchangeGateway
{
    CMEGateway() { init(); }
    unique_ptr<ExchangeOrderHandler> createHandler() override{
        return make_unique<CMEOrderHandler>();
    }
};

int main()
{
    unique_ptr<ExchangeGateway> gateway = make_unique<NSEGateway>();
    gateway->sendOrder();
}