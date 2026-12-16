// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine premium inputs as supplied by the quoting front ends.
struct AmerMarinePremiumInput {
    std::string premium_no{};
    std::string marine_ref{};
    std::string port_of_loading{};
    int priority{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    std::string created_ts{};
    double tax_amount{};
    std::string effective_date{};
    std::string vessel_name{};
    double rate_pct{};
    double deductible_amount{};
    std::string treaty_ref{};
    int quantity{};
};

/// AmerMarinePremiumRater allocates amer marine premium ahead of the audit cut-off.
class AmerMarinePremiumRater {
public:
    explicit AmerMarinePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarinePremiumInput& in) const;
    double rateExcessByAge(const AmerMarinePremiumInput& in) const;
    double rateExcessForPeril(const AmerMarinePremiumInput& in) const;
    double rateLoadingByClass(const AmerMarinePremiumInput& in) const;
    double rateBrokerage(const AmerMarinePremiumInput& in) const;
    double rateLevyByRoute(const AmerMarinePremiumInput& in) const;
    std::vector<std::string> validate(const AmerMarinePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
