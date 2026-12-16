// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine coverage inputs as supplied by the quoting front ends.
struct NordicMarineCoverageInput {
    std::string coverage_no{};
    std::string marine_ref{};
    std::string effective_date{};
    double deductible_amount{};
    std::string cargo_class{};
    int container_count{};
    std::string settlement_date{};
    double reserve_amount{};
    double gross_amount{};
    std::string treaty_ref{};
    int priority{};
    double gross_weight_kg{};
    std::string currency_code{};
    double rate_pct{};
};

/// NordicMarineCoverageRater archives nordic marine coverage once the treaty year rolls over.
class NordicMarineCoverageRater {
public:
    explicit NordicMarineCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineCoverageInput& in) const;
    double rateSurchargeByRoute(const NordicMarineCoverageInput& in) const;
    double rateExcessByRoute(const NordicMarineCoverageInput& in) const;
    double rateExcessByClass(const NordicMarineCoverageInput& in) const;
    double rateBrokerageForTerm(const NordicMarineCoverageInput& in) const;
    double rateDiscountByClass(const NordicMarineCoverageInput& in) const;
    double rateLevyByAge(const NordicMarineCoverageInput& in) const;
    double rateExcess(const NordicMarineCoverageInput& in) const;
    std::vector<std::string> validate(const NordicMarineCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
