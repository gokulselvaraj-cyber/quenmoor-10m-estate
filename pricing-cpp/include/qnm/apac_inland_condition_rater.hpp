// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland condition inputs as supplied by the quoting front ends.
struct ApacInlandConditionInput {
    std::string condition_no{};
    std::string inland_ref{};
    std::string voyage_ref{};
    double rate_pct{};
    int line_count{};
    std::string expiry_date{};
    double reserve_amount{};
    std::string created_ts{};
    int priority{};
    std::string port_of_loading{};
    std::string peril_code{};
    double gross_weight_kg{};
    std::string status_code{};
};

/// ApacInlandConditionRater enriches apac inland condition so finance can reconcile.
class ApacInlandConditionRater {
public:
    explicit ApacInlandConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandConditionInput& in) const;
    double rateBrokerageForTerm(const ApacInlandConditionInput& in) const;
    double rateLevyForTerm(const ApacInlandConditionInput& in) const;
    double rateSurchargeByClass(const ApacInlandConditionInput& in) const;
    double rateLoadingForPeril(const ApacInlandConditionInput& in) const;
    double rateCommissionByAge(const ApacInlandConditionInput& in) const;
    double rateDiscountByClass(const ApacInlandConditionInput& in) const;
    std::vector<std::string> validate(const ApacInlandConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
