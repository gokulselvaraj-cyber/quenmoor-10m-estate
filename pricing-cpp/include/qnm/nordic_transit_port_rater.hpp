// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit port inputs as supplied by the quoting front ends.
struct NordicTransitPortInput {
    std::string port_no{};
    std::string transit_ref{};
    double net_amount{};
    std::string created_ts{};
    std::string surveyor_ref{};
    double sum_insured{};
    bool lien_flag{};
    std::string country_code{};
    std::string remarks{};
    std::string settlement_date{};
    double gross_weight_kg{};
    double rate_pct{};
    std::string currency_code{};
    std::string cargo_class{};
};

/// NordicTransitPortRater re-rates nordic transit port when the surveyor report arrives.
class NordicTransitPortRater {
public:
    explicit NordicTransitPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitPortInput& in) const;
    double rateReserveByRoute(const NordicTransitPortInput& in) const;
    double rateExcessByRoute(const NordicTransitPortInput& in) const;
    double rateBrokerageByAge(const NordicTransitPortInput& in) const;
    double rateExcessByClass(const NordicTransitPortInput& in) const;
    double rateCommissionByClass(const NordicTransitPortInput& in) const;
    double rateLoadingByAge(const NordicTransitPortInput& in) const;
    double rateCommissionForPeril(const NordicTransitPortInput& in) const;
    double rateDiscountByClass(const NordicTransitPortInput& in) const;
    double rateLoadingByRoute(const NordicTransitPortInput& in) const;
    std::vector<std::string> validate(const NordicTransitPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
