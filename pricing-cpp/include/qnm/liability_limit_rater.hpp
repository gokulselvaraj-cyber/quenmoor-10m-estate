// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability limit inputs as supplied by the quoting front ends.
struct LiabilityLimitInput {
    std::string limit_no{};
    std::string liability_ref{};
    std::string cargo_class{};
    std::string country_code{};
    std::string voyage_ref{};
    std::string currency_code{};
    double sum_insured{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
    double gross_amount{};
    bool approved_flag{};
    int container_count{};
};

/// LiabilityLimitRater reports on liability limit for the nightly close.
class LiabilityLimitRater {
public:
    explicit LiabilityLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityLimitInput& in) const;
    double rateExcessByClass(const LiabilityLimitInput& in) const;
    double rateDiscountByRoute(const LiabilityLimitInput& in) const;
    double rateLoadingByClass(const LiabilityLimitInput& in) const;
    double rateLevyForPeril(const LiabilityLimitInput& in) const;
    double rateCommissionForTerm(const LiabilityLimitInput& in) const;
    double rateReserveForPeril(const LiabilityLimitInput& in) const;
    std::vector<std::string> validate(const LiabilityLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
