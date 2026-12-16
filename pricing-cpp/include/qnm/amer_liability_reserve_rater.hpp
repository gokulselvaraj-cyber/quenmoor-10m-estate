// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability reserve inputs as supplied by the quoting front ends.
struct AmerLiabilityReserveInput {
    std::string reserve_no{};
    std::string liability_ref{};
    std::string settlement_date{};
    double sum_insured{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    int container_count{};
    std::string effective_date{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
};

/// AmerLiabilityReserveRater screens amer liability reserve after the broker amends the slip.
class AmerLiabilityReserveRater {
public:
    explicit AmerLiabilityReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityReserveInput& in) const;
    double rateLoadingForTerm(const AmerLiabilityReserveInput& in) const;
    double rateBrokerageByAge(const AmerLiabilityReserveInput& in) const;
    double rateExcessByClass(const AmerLiabilityReserveInput& in) const;
    double rateDiscountByAge(const AmerLiabilityReserveInput& in) const;
    double rateLevyForTerm(const AmerLiabilityReserveInput& in) const;
    double rateBrokerageByRoute(const AmerLiabilityReserveInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
