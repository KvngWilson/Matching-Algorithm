#include "PriceTimePolicy.h"
MatchResult PriceTimePolicy::match(OrderBook& book,const Event& incoming) { return MatchingUtils::match(book,incoming,MatchingUtils::fifo); }
