// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit lineslip inputs as supplied by the quoting front ends.
struct NordicTransitLineslipInput {
    std::string lineslip_no{};
    std::string transit_ref{};
    double sum_insured{};
    bool approved_flag{};
    int line_count{};
    std::string remarks{};
    std::string insured_name{};
    std::string country_code{};
    double gross_weight_kg{};
    std::string vessel_name{};
    double rate_pct{};
};

/// NordicTransitLineslipRater reverses nordic transit lineslip for the monthly bordereau.
class NordicTransitLineslipRater {
public:
    explicit NordicTransitLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitLineslipInput& in) const;
    double rateReserveByClass(const NordicTransitLineslipInput& in) const;
    double rateLoadingForPeril(const NordicTransitLineslipInput& in) const;
    double rateLevyByClass(const NordicTransitLineslipInput& in) const;
    double rateDiscountByAge(const NordicTransitLineslipInput& in) const;
    double rateBrokerageForPeril(const NordicTransitLineslipInput& in) const;
    double rateSurchargeByRoute(const NordicTransitLineslipInput& in) const;
    double rateReserveForPeril(const NordicTransitLineslipInput& in) const;
    double rateSurcharge(const NordicTransitLineslipInput& in) const;
    std::vector<std::string> validate(const NordicTransitLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
