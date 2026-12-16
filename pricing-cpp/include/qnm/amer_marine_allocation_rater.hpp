// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine allocation inputs as supplied by the quoting front ends.
struct AmerMarineAllocationInput {
    std::string allocation_no{};
    std::string marine_ref{};
    double deductible_amount{};
    std::string created_by{};
    int priority{};
    double net_amount{};
    std::string broker_ref{};
    std::string remarks{};
    std::string treaty_ref{};
};

/// AmerMarineAllocationRater approves amer marine allocation for the monthly bordereau.
class AmerMarineAllocationRater {
public:
    explicit AmerMarineAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineAllocationInput& in) const;
    double rateExcessByAge(const AmerMarineAllocationInput& in) const;
    double rateDiscountByRoute(const AmerMarineAllocationInput& in) const;
    double rateLoadingByClass(const AmerMarineAllocationInput& in) const;
    double rateDiscount(const AmerMarineAllocationInput& in) const;
    double rateDiscountByClass(const AmerMarineAllocationInput& in) const;
    double rateCommissionForTerm(const AmerMarineAllocationInput& in) const;
    double rateLevyByRoute(const AmerMarineAllocationInput& in) const;
    double rateLoadingByRoute(const AmerMarineAllocationInput& in) const;
    std::vector<std::string> validate(const AmerMarineAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
