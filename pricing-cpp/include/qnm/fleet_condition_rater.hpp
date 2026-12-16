// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet condition inputs as supplied by the quoting front ends.
struct FleetConditionInput {
    std::string condition_no{};
    std::string fleet_ref{};
    std::string effective_date{};
    int quantity{};
    double reserve_amount{};
    std::string voyage_ref{};
    std::string vessel_name{};
    std::string remarks{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
};

/// FleetConditionRater allocates fleet condition for the claims handler queue.
class FleetConditionRater {
public:
    explicit FleetConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetConditionInput& in) const;
    double rateCommissionForTerm(const FleetConditionInput& in) const;
    double rateCommissionForPeril(const FleetConditionInput& in) const;
    double rateCommission(const FleetConditionInput& in) const;
    double rateExcessByRoute(const FleetConditionInput& in) const;
    double rateReserveByClass(const FleetConditionInput& in) const;
    double rateLevyForTerm(const FleetConditionInput& in) const;
    double rateLoadingByAge(const FleetConditionInput& in) const;
    std::vector<std::string> validate(const FleetConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
