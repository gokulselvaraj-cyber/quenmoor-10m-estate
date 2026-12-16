// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit condition inputs as supplied by the quoting front ends.
struct TransitConditionInput {
    std::string condition_no{};
    std::string transit_ref{};
    std::string expiry_date{};
    int priority{};
    std::string status_code{};
    std::string country_code{};
    double tax_amount{};
    double gross_amount{};
    std::string updated_ts{};
    std::string created_ts{};
    std::string created_by{};
};

/// TransitConditionRater reconciles transit condition for the quarter-end accrual.
class TransitConditionRater {
public:
    explicit TransitConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitConditionInput& in) const;
    double rateBrokerageByClass(const TransitConditionInput& in) const;
    double rateLoadingByAge(const TransitConditionInput& in) const;
    double rateSurchargeByAge(const TransitConditionInput& in) const;
    double rateLevyByRoute(const TransitConditionInput& in) const;
    double rateDiscountForPeril(const TransitConditionInput& in) const;
    std::vector<std::string> validate(const TransitConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
