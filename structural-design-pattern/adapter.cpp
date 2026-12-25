#include <iostream>
using namespace std;


// ------------------------------------ We cannot amend this --------------------------
struct ExchangeA
{
    void addSymbol(const string& sym)
    {
        cout<<"sub to exc A\n";
    }
};

struct ExchangeB
{
    void addSubscription(const string& sym)
    {
        cout<<"sub to exc B\n";
    }
};

// ------------------------------------ We cannot amend this --------------------------

// Our trading engine expects the IMarketData interface
struct IMarketData
{
    virtual void subscribe(const string& feed)= 0;
    virtual ~IMarketData() = default;
};

//Adapter for exchange A
struct ExchangeAAdapter : public IMarketData
{
    ExchangeA& exA;
    ExchangeAAdapter(ExchangeA& exA) : exA(exA) {}
    void subscribe(const string& feed) override
    {
        exA.addSymbol(feed);
    }
};

//Adapter for exchange B
struct ExchangeBAdapter : public IMarketData
{
    ExchangeB& exB;
    ExchangeBAdapter(ExchangeB& exB) : exB(exB) {}
    void subscribe(const string& feed) override
    {
        exB.addSubscription(feed);
    }
};

struct TradingEngine
{
    IMarketData* feed;

    TradingEngine(IMarketData* feed): feed(feed) {}
    void start()
    {
        feed->subscribe("EURUSD");
    }
};

int main()
{
    ExchangeA exA;
    ExchangeAAdapter exAdapter(exA);
    TradingEngine te(&exAdapter);
    te.start();
}

