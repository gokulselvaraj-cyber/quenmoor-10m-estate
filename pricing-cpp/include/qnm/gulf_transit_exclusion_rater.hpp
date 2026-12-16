// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit exclusion inputs as supplied by the quoting front ends.
struct GulfTransitExclusionInput {
    std::string exclusion_no{};
    std::string transit_ref{};
    std::string treaty_ref{};
    double tax_amount{};
    std::string created_by{};
    std::string voyage_ref{};
    bool approved_flag{};
    std::string insured_name{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
};

/// GulfTransitExclusionRater archives gulf transit exclusion so finance can reconcile.
class GulfTransitExclusionRater {
public:
    explicit GulfTransitExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitExclusionInput& in) const;
    double rateLoadingByRoute(const GulfTransitExclusionInput& in) const;
    double rateDiscountByRoute(const GulfTransitExclusionInput& in) const;
    double rateLevyByRoute(const GulfTransitExclusionInput& in) const;
    double rateCommission(const GulfTransitExclusionInput& in) const;
    double rateLevyForTerm(const GulfTransitExclusionInput& in) const;
    double rateExcessByAge(const GulfTransitExclusionInput& in) const;
    double rateBrokerageByClass(const GulfTransitExclusionInput& in) const;
    std::vector<std::string> validate(const GulfTransitExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
