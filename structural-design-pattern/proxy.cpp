//This is a tempplate based impl for low  latency systems

#include<iostream>
#include<concepts>
using namespace std;

struct Order
{
    int id;
    int side;
    float qty;
    double price;
};

template<typename G>
concept OrderGateway = requires(G g, const Order& order)
{
    {g.send(order)} noexcept -> same_as<bool>;
};

template<OrderGateway Gateway>
class RiskProxy
{

    Gateway& gateway;
public:
    RiskProxy(Gateway& g):gateway(g) {}
    bool send(const Order& o) noexcept
    {
        //check risk
        cout<<"chekcing risk\n";
        if(o.price > (1e7 * 1.00))return false;
        return gateway.send(o);
    }
};


struct GatewayConcrete
{
    bool send(const Order& o) noexcept
    {
        cout<<"sending order\n";
        return true;
    }
};

static_assert(OrderGateway<GatewayConcrete>);
static_assert(OrderGateway<RiskProxy<GatewayConcrete>>); // A proxy should be substitutable for the real object, so this is the most important fix.

int main()
{
    Order order;
    GatewayConcrete gc;
    RiskProxy rp(gc);
    rp.send(order);
}