// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker condition inputs as supplied by the quoting front ends.
struct EmeaBrokerConditionInput {
    std::string condition_no{};
    std::string broker_ref{};
    std::string remarks{};
    double net_amount{};
    std::string effective_date{};
    double rate_pct{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string settlement_date{};
};

/// EmeaBrokerConditionRater archives emea broker condition ahead of the audit cut-off.
class EmeaBrokerConditionRater {
public:
    explicit EmeaBrokerConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerConditionInput& in) const;
    double rateReserveByAge(const EmeaBrokerConditionInput& in) const;
    double rateLevyByClass(const EmeaBrokerConditionInput& in) const;
    double rateCommissionByAge(const EmeaBrokerConditionInput& in) const;
    double rateBrokerageByClass(const EmeaBrokerConditionInput& in) const;
    double rateBrokerageByRoute(const EmeaBrokerConditionInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
