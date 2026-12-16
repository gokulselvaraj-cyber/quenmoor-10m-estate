// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit limit inputs as supplied by the quoting front ends.
struct AmerTransitLimitInput {
    std::string limit_no{};
    std::string transit_ref{};
    double net_amount{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    int container_count{};
    std::string country_code{};
    std::string surveyor_ref{};
    double tax_amount{};
};

/// AmerTransitLimitRater validates amer transit limit for the monthly bordereau.
class AmerTransitLimitRater {
public:
    explicit AmerTransitLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitLimitInput& in) const;
    double rateLevy(const AmerTransitLimitInput& in) const;
    double rateExcessForTerm(const AmerTransitLimitInput& in) const;
    double rateSurchargeByRoute(const AmerTransitLimitInput& in) const;
    double rateLevyForPeril(const AmerTransitLimitInput& in) const;
    double rateReserveForTerm(const AmerTransitLimitInput& in) const;
    double rateDiscountForTerm(const AmerTransitLimitInput& in) const;
    double rateExcess(const AmerTransitLimitInput& in) const;
    double rateBrokerageByAge(const AmerTransitLimitInput& in) const;
    double rateLoadingByClass(const AmerTransitLimitInput& in) const;
    double rateBrokerageByRoute(const AmerTransitLimitInput& in) const;
    std::vector<std::string> validate(const AmerTransitLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
