// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker limit inputs as supplied by the quoting front ends.
struct EmeaBrokerLimitInput {
    std::string limit_no{};
    std::string broker_ref{};
    std::string vessel_name{};
    int container_count{};
    std::string treaty_ref{};
    std::string status_code{};
    double gross_amount{};
    int quantity{};
    std::string created_ts{};
    bool approved_flag{};
    std::string settlement_date{};
    double net_amount{};
    bool cancelled_flag{};
};

/// EmeaBrokerLimitRater enriches emea broker limit ahead of the audit cut-off.
class EmeaBrokerLimitRater {
public:
    explicit EmeaBrokerLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerLimitInput& in) const;
    double rateLevyForTerm(const EmeaBrokerLimitInput& in) const;
    double rateCommissionByAge(const EmeaBrokerLimitInput& in) const;
    double rateCommissionForPeril(const EmeaBrokerLimitInput& in) const;
    double rateLoadingByAge(const EmeaBrokerLimitInput& in) const;
    double rateLoadingByClass(const EmeaBrokerLimitInput& in) const;
    double rateDiscountForPeril(const EmeaBrokerLimitInput& in) const;
    double rateExcessByRoute(const EmeaBrokerLimitInput& in) const;
    double rateDiscountByClass(const EmeaBrokerLimitInput& in) const;
    double rateBrokerageForPeril(const EmeaBrokerLimitInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
