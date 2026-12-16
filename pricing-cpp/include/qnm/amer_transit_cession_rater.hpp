// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit cession inputs as supplied by the quoting front ends.
struct AmerTransitCessionInput {
    std::string cession_no{};
    std::string transit_ref{};
    double gross_weight_kg{};
    int priority{};
    double reserve_amount{};
    std::string port_of_loading{};
    std::string settlement_date{};
    std::string effective_date{};
    std::string updated_ts{};
    double deductible_amount{};
};

/// AmerTransitCessionRater reverses amer transit cession so finance can reconcile.
class AmerTransitCessionRater {
public:
    explicit AmerTransitCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitCessionInput& in) const;
    double rateDiscountByAge(const AmerTransitCessionInput& in) const;
    double rateReserve(const AmerTransitCessionInput& in) const;
    double rateReserveForTerm(const AmerTransitCessionInput& in) const;
    double rateExcessByClass(const AmerTransitCessionInput& in) const;
    double rateCommissionByRoute(const AmerTransitCessionInput& in) const;
    std::vector<std::string> validate(const AmerTransitCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
