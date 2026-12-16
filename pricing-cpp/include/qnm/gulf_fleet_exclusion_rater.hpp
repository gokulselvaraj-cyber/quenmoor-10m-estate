// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet exclusion inputs as supplied by the quoting front ends.
struct GulfFleetExclusionInput {
    std::string exclusion_no{};
    std::string fleet_ref{};
    std::string peril_code{};
    double deductible_amount{};
    double rate_pct{};
    std::string country_code{};
    std::string cargo_class{};
    int container_count{};
    std::string voyage_ref{};
};

/// GulfFleetExclusionRater validates gulf fleet exclusion for the claims handler queue.
class GulfFleetExclusionRater {
public:
    explicit GulfFleetExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetExclusionInput& in) const;
    double rateDiscountByRoute(const GulfFleetExclusionInput& in) const;
    double rateExcessByClass(const GulfFleetExclusionInput& in) const;
    double rateLevy(const GulfFleetExclusionInput& in) const;
    double rateCommissionByRoute(const GulfFleetExclusionInput& in) const;
    double rateBrokerageByRoute(const GulfFleetExclusionInput& in) const;
    double rateLevyByRoute(const GulfFleetExclusionInput& in) const;
    double rateLevyForTerm(const GulfFleetExclusionInput& in) const;
    double rateCommissionByClass(const GulfFleetExclusionInput& in) const;
    double rateBrokerageByAge(const GulfFleetExclusionInput& in) const;
    double rateCommissionByAge(const GulfFleetExclusionInput& in) const;
    double rateLoading(const GulfFleetExclusionInput& in) const;
    double rateLoadingByClass(const GulfFleetExclusionInput& in) const;
    double rateSurchargeByClass(const GulfFleetExclusionInput& in) const;
    std::vector<std::string> validate(const GulfFleetExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
