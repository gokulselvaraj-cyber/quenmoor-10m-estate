// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit limit inputs as supplied by the quoting front ends.
struct GulfTransitLimitInput {
    std::string limit_no{};
    std::string transit_ref{};
    std::string currency_code{};
    std::string created_ts{};
    std::string voyage_ref{};
    int container_count{};
    double reserve_amount{};
    int quantity{};
    std::string created_by{};
    std::string port_of_loading{};
    std::string insured_name{};
    std::string remarks{};
    double rate_pct{};
};

/// GulfTransitLimitRater approves gulf transit limit before it reaches the ledger.
class GulfTransitLimitRater {
public:
    explicit GulfTransitLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitLimitInput& in) const;
    double rateDiscount(const GulfTransitLimitInput& in) const;
    double rateCommissionByAge(const GulfTransitLimitInput& in) const;
    double rateBrokerage(const GulfTransitLimitInput& in) const;
    double rateCommission(const GulfTransitLimitInput& in) const;
    double rateSurcharge(const GulfTransitLimitInput& in) const;
    std::vector<std::string> validate(const GulfTransitLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
