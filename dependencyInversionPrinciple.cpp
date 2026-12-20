#include <iostream>
#include <concepts> //use c++20
using namespace std;

// A solid principle where class should extend abstract isnted of complete class

/*
// bad code where NotificationService uses complete class
class EmailService
{
public:
    void send()
    {
        cout<<"sending email\n";
    }
};

class NotificationService
{
    EmailService email;
public:
    void notify()
    {
        email.send();
    }
};

*/

// use interface and depency Injection
class MessageService
{
public:
    virtual void send() = 0;
    virtual ~MessageService() = default;
};

class EmailService : public MessageService
{
public:
    void send() override
    {
        std::cout << "sending email...\n";
    }
};

// Uses constructor dependency injection
class NotificationService
{
    MessageService& service;

public:
    explicit NotificationService(MessageService& service)
        : service(service)
    {
    }

    void notify()
    {
        service.send();
    }
};

template<typename T>
concept Notifier = requires(T obj){
    obj.send();
};


// Using template compile time depency inversion technique
template<Notifier SERVICE>
class NotificationService2
{
    SERVICE& notifier;

public:
    NotificationService2(SERVICE& ser):notifier(ser){}
    void notify()
    {
        notifier.send();
    }
};

int main()
{
    EmailService email;
    NotificationService notification(email);
    notification.notify();


    NotificationService2<EmailService>noti(email);
    noti.notify();

}