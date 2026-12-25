#include <iostream>
using namespace std;

//common interface
struct IOrderExecutor
{
    virtual void execute()=0;
    virtual ~IOrderExecutor()=default;
};

//concrete base class 
struct OrderExecutor : public IOrderExecutor
{
    void execute() override
    {
        cout<<"Executing order\n";
    }
};

// decorator 
struct LoggingExecutor : public IOrderExecutor
{
    IOrderExecutor& executor;
    LoggingExecutor(IOrderExecutor& exec) : executor(exec) {}
    void execute() override
    {
        cout<<"Logging order details\n";
        executor.execute();
    }
};


// decorator 
struct MetricsExecutor : public IOrderExecutor
{
    IOrderExecutor& executor;
    MetricsExecutor(IOrderExecutor& exec) : executor(exec) {}
    void execute() override
    {
        cout<<"adding metrics to databse\n";
        executor.execute();
    }
};


int main()
{
    OrderExecutor oe;
    MetricsExecutor me(oe);
    LoggingExecutor le(me);
    le.execute();
}

