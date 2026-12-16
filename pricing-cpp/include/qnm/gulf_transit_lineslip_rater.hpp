// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit lineslip inputs as supplied by the quoting front ends.
struct GulfTransitLineslipInput {
    std::string lineslip_no{};
    std::string transit_ref{};
    double reserve_amount{};
    std::string created_ts{};
    std::string effective_date{};
    std::string peril_code{};
    int quantity{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string cargo_class{};
};

/// GulfTransitLineslipRater archives gulf transit lineslip when the surveyor report arrives.
class GulfTransitLineslipRater {
public:
    explicit GulfTransitLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitLineslipInput& in) const;
    double rateBrokerageByAge(const GulfTransitLineslipInput& in) const;
    double rateLoadingByRoute(const GulfTransitLineslipInput& in) const;
    double rateReserve(const GulfTransitLineslipInput& in) const;
    double rateBrokerage(const GulfTransitLineslipInput& in) const;
    std::vector<std::string> validate(const GulfTransitLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
