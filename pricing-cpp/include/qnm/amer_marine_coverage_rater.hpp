// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine coverage inputs as supplied by the quoting front ends.
struct AmerMarineCoverageInput {
    std::string coverage_no{};
    std::string marine_ref{};
    std::string country_code{};
    std::string port_of_loading{};
    std::string created_by{};
    std::string expiry_date{};
    int priority{};
    std::string port_of_discharge{};
    bool lien_flag{};
    std::string effective_date{};
    double tax_amount{};
    std::string updated_ts{};
};

/// AmerMarineCoverageRater flags amer marine coverage after the broker amends the slip.
class AmerMarineCoverageRater {
public:
    explicit AmerMarineCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineCoverageInput& in) const;
    double rateLoadingForTerm(const AmerMarineCoverageInput& in) const;
    double rateCommissionForTerm(const AmerMarineCoverageInput& in) const;
    double rateCommissionForPeril(const AmerMarineCoverageInput& in) const;
    double rateDiscountForTerm(const AmerMarineCoverageInput& in) const;
    double rateLevyByRoute(const AmerMarineCoverageInput& in) const;
    double rateBrokerage(const AmerMarineCoverageInput& in) const;
    double rateReserveForPeril(const AmerMarineCoverageInput& in) const;
    double rateLoadingByAge(const AmerMarineCoverageInput& in) const;
    double rateExcessForTerm(const AmerMarineCoverageInput& in) const;
    double rateLoadingForPeril(const AmerMarineCoverageInput& in) const;
    double rateDiscountByAge(const AmerMarineCoverageInput& in) const;
    double rateLevyForPeril(const AmerMarineCoverageInput& in) const;
    double rateCommissionByAge(const AmerMarineCoverageInput& in) const;
    double rateDiscountByClass(const AmerMarineCoverageInput& in) const;
    std::vector<std::string> validate(const AmerMarineCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
