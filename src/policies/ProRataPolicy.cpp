#include "ProRataPolicy.h"
MatchResult ProRataPolicy::match(OrderBook& book,const Event& incoming) { return MatchingUtils::match(book,incoming,MatchingUtils::proRata); }
