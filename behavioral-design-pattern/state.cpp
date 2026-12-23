#include<iostream>
#include<memory>
using namespace std;

// GoF pattern uses state concrete classes and it has some drawbacks like-
// 1 dynamic allocation on state change
// 2 Virtual dispatch


/*
state interface will contain- acknowledge and execute
NewState, LiveState, filledState
Context 
*/


/* state interface
We chose acknowledge() and execute() to demonstrate two operations whose behaviour changes depending on the order's current state.
*/
struct IOrderState
{
    virtual unique_ptr<IOrderState> acknowledge() = 0;
    virtual unique_ptr<IOrderState> execute() = 0;
    virtual ~IOrderState() = default;
};

//concrete state
struct FilledState : public IOrderState
{
    unique_ptr<IOrderState> acknowledge() override {
        cout<<"Already filled \n";
        return {};
    }

    unique_ptr<IOrderState> execute() override {
        cout<<"Already Filled\n";
        return {};
    }
};

//concrete state
struct LiveState : public IOrderState
{
    unique_ptr<IOrderState> acknowledge() override {
        cout<<"Already acknowledged \n";
        return {};
    }

    unique_ptr<IOrderState> execute() override {
        cout<<"Executing order now, changing state to Filled\n";
        return make_unique<FilledState>();
    }
};

//concrete state
struct NewState : public IOrderState
{
    unique_ptr<IOrderState> acknowledge() override {
        cout<<"Acknowledging the order now, ack and changing state to live\n";
        return make_unique<LiveState>();
    }

    unique_ptr<IOrderState> execute() override {
        cout<<"Cannot execute order now, order not in live state\n";
        return {};
    }
};


//context
class Order
{
    unique_ptr<IOrderState>state;
public:
    explicit Order(std::unique_ptr<IOrderState> initialState)
        : state(std::move(initialState)) {}

    void execute()
    {
        auto newState = state->execute();
        if(newState)
        {
            state=move(newState);
        }
    }

    void ack()
    {
        auto newState = state->acknowledge();
        if(newState)
        {
            state=move(newState);
        }
    }
};

//client code
int main()
{
    Order order(make_unique<NewState>());
    order.execute();
    order.ack();
    order.execute();

}

/*
Note: The ququivalent low latency enum based impl of above will be

// Possible states
enum class OrderState {
    NEW,
    LIVE,
    FILLED
};

// Context
class Order {
private:
    OrderState state{OrderState::NEW};

public:
    void execute() {
        switch (state) {
            case OrderState::NEW:
                cout << "Cannot execute order now, order not in live state\n";
                break;

            case OrderState::LIVE:
                cout << "Executing order now, changing state to Filled\n";
                state = OrderState::FILLED;
                break;

            case OrderState::FILLED:
                cout << "Already Filled\n";
                break;
        }
    }

    void ack() {
        switch (state) {
            case OrderState::NEW:
                cout << "Acknowledging the order, changing state to Live\n";
                state = OrderState::LIVE;
                break;

            case OrderState::LIVE:
                cout << "Already acknowledged\n";
                break;

            case OrderState::FILLED:
                cout << "Already filled\n";
                break;
        }
    }
};

// Client
int main() {
    Order order;

    order.execute();
    order.ack();
    order.execute();
    order.execute();
}

*/