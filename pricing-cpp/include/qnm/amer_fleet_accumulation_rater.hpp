// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet accumulation inputs as supplied by the quoting front ends.
struct AmerFleetAccumulationInput {
    std::string accumulation_no{};
    std::string fleet_ref{};
    double net_amount{};
    int container_count{};
    double gross_weight_kg{};
    std::string effective_date{};
    std::string currency_code{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string cargo_class{};
    std::string treaty_ref{};
};

/// AmerFleetAccumulationRater reverses amer fleet accumulation after the broker amends the slip.
class AmerFleetAccumulationRater {
public:
    explicit AmerFleetAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetAccumulationInput& in) const;
    double rateExcessByClass(const AmerFleetAccumulationInput& in) const;
    double rateCommissionByClass(const AmerFleetAccumulationInput& in) const;
    double rateBrokerageByRoute(const AmerFleetAccumulationInput& in) const;
    double rateCommissionForPeril(const AmerFleetAccumulationInput& in) const;
    std::vector<std::string> validate(const AmerFleetAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
