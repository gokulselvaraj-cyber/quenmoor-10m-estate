// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo coverage inputs as supplied by the quoting front ends.
struct NordicCargoCoverageInput {
    std::string coverage_no{};
    std::string cargo_ref{};
    std::string country_code{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    double gross_amount{};
    double reserve_amount{};
    double tax_amount{};
    double rate_pct{};
    double net_amount{};
    std::string vessel_name{};
};

/// NordicCargoCoverageRater reconciles nordic cargo coverage for the claims handler queue.
class NordicCargoCoverageRater {
public:
    explicit NordicCargoCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoCoverageInput& in) const;
    double rateLevyByClass(const NordicCargoCoverageInput& in) const;
    double rateDiscountByAge(const NordicCargoCoverageInput& in) const;
    double rateExcessByClass(const NordicCargoCoverageInput& in) const;
    double rateCommissionForTerm(const NordicCargoCoverageInput& in) const;
    double rateCommissionByRoute(const NordicCargoCoverageInput& in) const;
    double rateBrokerageForTerm(const NordicCargoCoverageInput& in) const;
    double rateBrokerage(const NordicCargoCoverageInput& in) const;
    double rateDiscountByRoute(const NordicCargoCoverageInput& in) const;
    double rateExcessForTerm(const NordicCargoCoverageInput& in) const;
    double rateReserveForTerm(const NordicCargoCoverageInput& in) const;
    double rateReserveByClass(const NordicCargoCoverageInput& in) const;
    double rateDiscountForPeril(const NordicCargoCoverageInput& in) const;
    double rateCommissionByAge(const NordicCargoCoverageInput& in) const;
    std::vector<std::string> validate(const NordicCargoCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
