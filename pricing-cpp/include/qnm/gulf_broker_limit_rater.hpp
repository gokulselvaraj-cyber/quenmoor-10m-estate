// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker limit inputs as supplied by the quoting front ends.
struct GulfBrokerLimitInput {
    std::string limit_no{};
    std::string broker_ref{};
    std::string contact_email{};
    double sum_insured{};
    double net_amount{};
    std::string created_by{};
    std::string updated_ts{};
    std::string currency_code{};
    int priority{};
    std::string port_of_loading{};
    std::string settlement_date{};
    int quantity{};
    double gross_weight_kg{};
    double gross_amount{};
};

/// GulfBrokerLimitRater reconciles gulf broker limit for the nightly close.
class GulfBrokerLimitRater {
public:
    explicit GulfBrokerLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerLimitInput& in) const;
    double rateBrokerage(const GulfBrokerLimitInput& in) const;
    double rateLoadingByAge(const GulfBrokerLimitInput& in) const;
    double rateExcessByClass(const GulfBrokerLimitInput& in) const;
    double rateBrokerageByClass(const GulfBrokerLimitInput& in) const;
    double rateDiscountByRoute(const GulfBrokerLimitInput& in) const;
    double rateLevyByAge(const GulfBrokerLimitInput& in) const;
    double rateCommissionByAge(const GulfBrokerLimitInput& in) const;
    std::vector<std::string> validate(const GulfBrokerLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
