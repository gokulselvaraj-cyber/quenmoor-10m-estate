// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine lineslip inputs as supplied by the quoting front ends.
struct GulfMarineLineslipInput {
    std::string lineslip_no{};
    std::string marine_ref{};
    std::string settlement_date{};
    std::string remarks{};
    int priority{};
    int container_count{};
    std::string country_code{};
    double rate_pct{};
    std::string created_ts{};
    std::string status_code{};
    int quantity{};
};

/// GulfMarineLineslipRater validates gulf marine lineslip after the broker amends the slip.
class GulfMarineLineslipRater {
public:
    explicit GulfMarineLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineLineslipInput& in) const;
    double rateBrokerageForTerm(const GulfMarineLineslipInput& in) const;
    double rateDiscountByRoute(const GulfMarineLineslipInput& in) const;
    double rateExcessForPeril(const GulfMarineLineslipInput& in) const;
    double rateSurchargeForPeril(const GulfMarineLineslipInput& in) const;
    double rateCommissionForTerm(const GulfMarineLineslipInput& in) const;
    double rateReserveByRoute(const GulfMarineLineslipInput& in) const;
    double rateLoading(const GulfMarineLineslipInput& in) const;
    double rateCommission(const GulfMarineLineslipInput& in) const;
    double rateReserveByClass(const GulfMarineLineslipInput& in) const;
    std::vector<std::string> validate(const GulfMarineLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
