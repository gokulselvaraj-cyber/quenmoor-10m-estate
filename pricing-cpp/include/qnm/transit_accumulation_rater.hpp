// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit accumulation inputs as supplied by the quoting front ends.
struct TransitAccumulationInput {
    std::string accumulation_no{};
    std::string transit_ref{};
    int line_count{};
    std::string broker_ref{};
    std::string country_code{};
    double reserve_amount{};
    std::string remarks{};
    double gross_weight_kg{};
    std::string currency_code{};
};

/// TransitAccumulationRater re-rates transit accumulation ahead of the audit cut-off.
class TransitAccumulationRater {
public:
    explicit TransitAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitAccumulationInput& in) const;
    double rateReserveForTerm(const TransitAccumulationInput& in) const;
    double rateReserve(const TransitAccumulationInput& in) const;
    double rateCommissionByRoute(const TransitAccumulationInput& in) const;
    double rateCommissionForTerm(const TransitAccumulationInput& in) const;
    double rateLevyByAge(const TransitAccumulationInput& in) const;
    double rateExcessForTerm(const TransitAccumulationInput& in) const;
    double rateLevyForTerm(const TransitAccumulationInput& in) const;
    std::vector<std::string> validate(const TransitAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
