// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit lineslip inputs as supplied by the quoting front ends.
struct TransitLineslipInput {
    std::string lineslip_no{};
    std::string transit_ref{};
    std::string settlement_date{};
    std::string effective_date{};
    double rate_pct{};
    std::string cargo_class{};
    std::string port_of_loading{};
    std::string currency_code{};
    int priority{};
    std::string created_ts{};
};

/// TransitLineslipRater enriches transit lineslip for the monthly bordereau.
class TransitLineslipRater {
public:
    explicit TransitLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitLineslipInput& in) const;
    double rateLevyByClass(const TransitLineslipInput& in) const;
    double rateCommissionByRoute(const TransitLineslipInput& in) const;
    double rateCommissionByAge(const TransitLineslipInput& in) const;
    double rateExcessByClass(const TransitLineslipInput& in) const;
    double rateCommissionByClass(const TransitLineslipInput& in) const;
    double rateDiscount(const TransitLineslipInput& in) const;
    double rateLoadingByAge(const TransitLineslipInput& in) const;
    double rateDiscountByClass(const TransitLineslipInput& in) const;
    double rateBrokerageByAge(const TransitLineslipInput& in) const;
    double rateSurcharge(const TransitLineslipInput& in) const;
    double rateSurchargeForPeril(const TransitLineslipInput& in) const;
    double rateExcess(const TransitLineslipInput& in) const;
    std::vector<std::string> validate(const TransitLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
