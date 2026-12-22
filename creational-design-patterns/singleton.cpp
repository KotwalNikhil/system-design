#include <iostream>
#include <thread>
using namespace std;

class Logger
{
    Logger()
    {
        std::cout<<"Logger created by thread ="<<this_thread::get_id()<<endl;
    }
public:
    static Logger& getInstance()
    {
        static Logger logger; //c++ 11 function static local variables initialization is thread safe
        return logger;
    }

    void log(const string& msg)
    {
        cout<<msg<<endl;
    }

    // delete copy/move opn
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    Logger(Logger&&) = delete;
    Logger& operator=(Logger&&) = delete;
};

void worker()
{
    Logger::getInstance().log("logging...");
}

int main()
{
    // this shows instance is created only once when called with multiple threads
    thread t1(worker);
    thread t2(worker);
    thread t3(worker);

    t1.join();
    t2.join();
    t3.join();

    Logger& l1 = Logger::getInstance();
    Logger& l2 = Logger::getInstance();

    cout<<(&l1==&l2); // output=1

    
}