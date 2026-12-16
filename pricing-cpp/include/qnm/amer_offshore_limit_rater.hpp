// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore limit inputs as supplied by the quoting front ends.
struct AmerOffshoreLimitInput {
    std::string limit_no{};
    std::string offshore_ref{};
    double gross_amount{};
    int quantity{};
    std::string created_ts{};
    std::string surveyor_ref{};
    double rate_pct{};
    std::string cargo_class{};
    std::string country_code{};
    double net_amount{};
    double deductible_amount{};
    double tax_amount{};
    std::string remarks{};
};

/// AmerOffshoreLimitRater loads amer offshore limit before it reaches the ledger.
class AmerOffshoreLimitRater {
public:
    explicit AmerOffshoreLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreLimitInput& in) const;
    double rateSurchargeByClass(const AmerOffshoreLimitInput& in) const;
    double rateDiscountByAge(const AmerOffshoreLimitInput& in) const;
    double rateBrokerageByAge(const AmerOffshoreLimitInput& in) const;
    double rateLevy(const AmerOffshoreLimitInput& in) const;
    double rateReserveForPeril(const AmerOffshoreLimitInput& in) const;
    double rateSurchargeForTerm(const AmerOffshoreLimitInput& in) const;
    double rateExcessForPeril(const AmerOffshoreLimitInput& in) const;
    double rateReserveByAge(const AmerOffshoreLimitInput& in) const;
    double rateExcessForTerm(const AmerOffshoreLimitInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
