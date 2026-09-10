#include <string>
#include <memory>
#include "MatchingPolicyFactory.h"
#include "MatchingPolicy.h"
#include "PriceTimePolicy.h"
#include "ProRataPolicy.h"
#include "HybridPolicy.h"

std::unique_ptr<MatchingPolicy> MatchingPolicyFactory::createPolicy(const std::string &policyName)
{
    if (policyName == "PriceTime")
    {
        return std::make_unique<PriceTimePolicy>();
    }
    else if (policyName == "ProRata")
    {
        return std::make_unique<ProRataPolicy>();
    }
    else if (policyName == "Hybrid")
    {
        return std::make_unique<HybridPolicy>();
    }
    return nullptr;
}