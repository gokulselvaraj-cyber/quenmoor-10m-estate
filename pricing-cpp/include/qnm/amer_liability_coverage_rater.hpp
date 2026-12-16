// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability coverage inputs as supplied by the quoting front ends.
struct AmerLiabilityCoverageInput {
    std::string coverage_no{};
    std::string liability_ref{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    std::string effective_date{};
    std::string created_by{};
    std::string currency_code{};
    std::string settlement_date{};
    double tax_amount{};
    bool approved_flag{};
    std::string insured_name{};
    std::string updated_ts{};
};

/// AmerLiabilityCoverageRater flags amer liability coverage for the claims handler queue.
class AmerLiabilityCoverageRater {
public:
    explicit AmerLiabilityCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityCoverageInput& in) const;
    double rateDiscountByRoute(const AmerLiabilityCoverageInput& in) const;
    double rateReserveForTerm(const AmerLiabilityCoverageInput& in) const;
    double rateReserveByAge(const AmerLiabilityCoverageInput& in) const;
    double rateReserveByRoute(const AmerLiabilityCoverageInput& in) const;
    double rateLevyByAge(const AmerLiabilityCoverageInput& in) const;
    double rateDiscountForPeril(const AmerLiabilityCoverageInput& in) const;
    double rateLoadingForPeril(const AmerLiabilityCoverageInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
