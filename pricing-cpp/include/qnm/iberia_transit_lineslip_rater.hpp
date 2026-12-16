// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit lineslip inputs as supplied by the quoting front ends.
struct IberiaTransitLineslipInput {
    std::string lineslip_no{};
    std::string transit_ref{};
    double rate_pct{};
    double sum_insured{};
    std::string country_code{};
    int container_count{};
    std::string broker_ref{};
    int quantity{};
    std::string port_of_discharge{};
    double net_amount{};
    std::string port_of_loading{};
    std::string currency_code{};
};

/// IberiaTransitLineslipRater reconciles iberia transit lineslip when the vessel changes flag.
class IberiaTransitLineslipRater {
public:
    explicit IberiaTransitLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitLineslipInput& in) const;
    double rateSurchargeByRoute(const IberiaTransitLineslipInput& in) const;
    double rateExcessByRoute(const IberiaTransitLineslipInput& in) const;
    double rateLoadingByRoute(const IberiaTransitLineslipInput& in) const;
    double rateCommissionForTerm(const IberiaTransitLineslipInput& in) const;
    double rateSurchargeByClass(const IberiaTransitLineslipInput& in) const;
    std::vector<std::string> validate(const IberiaTransitLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
