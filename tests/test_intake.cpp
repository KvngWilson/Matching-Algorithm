#include "OrderIntake.h"
#include <cassert>
#include <thread>
int main(){
    OrderIntake q; std::thread producer([&]{for(uint64_t i=1;i<=10000;++i) q.enqueueOrder({EventType::NewOrder,i,1,1,"X","",OrderBookType::bid});});
    for(uint64_t i=1;i<=10000;){Event e;if(q.getNextOrder(e)){assert(e.orderId==i);++i;}else std::this_thread::yield();}
    producer.join();Event e;assert(!q.getNextOrder(e));assert(!q.validateOrder(e));
}
