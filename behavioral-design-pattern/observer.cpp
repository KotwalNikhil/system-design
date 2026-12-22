#include<iostream>
#include<vector>
#include<algorithm>
#include <cstdint>
using namespace std;

struct MarketData {
    std::string symbol;
    double bid;
    double ask;
    std::uint64_t sequence;
};

//observer interface
struct IObserver
{
    virtual void onMarketDataUpdate(const MarketData& md) = 0;
    virtual ~IObserver() = default;
};

//concrete class
struct PriceEngine : public IObserver
{
    void onMarketDataUpdate(const MarketData& md) override{
        cout<<"Received and generating price on market data "<<md.sequence<<endl;
    }
};

//Risk class
struct RiskEngine : public IObserver
{
    void onMarketDataUpdate(const MarketData& md) override{
        cout<<"Received and generating risk on market data "<<md.sequence<<endl;
    }
};

//context/subject/publisher
struct MarketDataFeed
{
    // In a typical Observer implementation, notification happens much more frequently than subscription or unsubscription. 
    // This makes vector a reasonable choice.
    vector<IObserver*>subscribers;
    void subscribe(IObserver* observer)
    {
        subscribers.push_back(observer);
    }

    void unsubscribe(IObserver* observer)
    {
        subscribers.erase(remove(subscribers.begin(), subscribers.end(), observer), subscribers.end());     
    }

    void publish(const MarketData& data) {
        for (IObserver* observer : subscribers) {
            observer->onMarketDataUpdate(data);
        }
    }
};

int main()
{
    IObserver* priceEngine = new PriceEngine();
    IObserver* riskEngine = new RiskEngine();

    MarketDataFeed feed;
    feed.subscribe(priceEngine);
    feed.subscribe(riskEngine);

    MarketData md{"EURUSD", 34.34,54.45, 12324};
    feed.publish(md);
    feed.unsubscribe(riskEngine);

    MarketData md2{"EURUSD", 34.34,54.45, 12325};
    feed.publish(md2);

}