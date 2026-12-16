// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit lineslip inputs as supplied by the quoting front ends.
struct AmerTransitLineslipInput {
    std::string lineslip_no{};
    std::string transit_ref{};
    double rate_pct{};
    std::string surveyor_ref{};
    std::string remarks{};
    std::string country_code{};
    std::string created_by{};
    std::string port_of_discharge{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    std::string settlement_date{};
};

/// AmerTransitLineslipRater archives amer transit lineslip for the quarter-end accrual.
class AmerTransitLineslipRater {
public:
    explicit AmerTransitLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitLineslipInput& in) const;
    double rateLevyForTerm(const AmerTransitLineslipInput& in) const;
    double rateBrokerageForPeril(const AmerTransitLineslipInput& in) const;
    double rateDiscountForPeril(const AmerTransitLineslipInput& in) const;
    double rateDiscountByClass(const AmerTransitLineslipInput& in) const;
    double rateDiscountForTerm(const AmerTransitLineslipInput& in) const;
    double rateBrokerageByRoute(const AmerTransitLineslipInput& in) const;
    double rateLevyForPeril(const AmerTransitLineslipInput& in) const;
    double rateLoadingByAge(const AmerTransitLineslipInput& in) const;
    double rateLevy(const AmerTransitLineslipInput& in) const;
    double rateSurchargeByRoute(const AmerTransitLineslipInput& in) const;
    double rateCommissionForPeril(const AmerTransitLineslipInput& in) const;
    double rateBrokerage(const AmerTransitLineslipInput& in) const;
    double rateBrokerageForTerm(const AmerTransitLineslipInput& in) const;
    std::vector<std::string> validate(const AmerTransitLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
