// MatchingPolicyFactory.h
// Factory for creating matching policy instances

#pragma once

#include <memory>
#include "MatchingPolicy.h"

class MatchingPolicyFactory
{
public:
    static std::unique_ptr<MatchingPolicy> createPolicy(const std::string &policyName);
};
