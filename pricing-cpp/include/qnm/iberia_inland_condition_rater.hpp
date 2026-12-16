// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland condition inputs as supplied by the quoting front ends.
struct IberiaInlandConditionInput {
    std::string condition_no{};
    std::string inland_ref{};
    double rate_pct{};
    double sum_insured{};
    std::string broker_ref{};
    double reserve_amount{};
    std::string insured_name{};
    std::string contact_email{};
    double deductible_amount{};
    bool cancelled_flag{};
    int line_count{};
    std::string cargo_class{};
    std::string effective_date{};
    std::string country_code{};
};

/// IberiaInlandConditionRater flags iberia inland condition for the quarter-end accrual.
class IberiaInlandConditionRater {
public:
    explicit IberiaInlandConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandConditionInput& in) const;
    double rateExcessForPeril(const IberiaInlandConditionInput& in) const;
    double rateLoadingForTerm(const IberiaInlandConditionInput& in) const;
    double rateLevyByClass(const IberiaInlandConditionInput& in) const;
    double rateSurchargeByAge(const IberiaInlandConditionInput& in) const;
    double rateBrokerageByClass(const IberiaInlandConditionInput& in) const;
    double rateBrokerageForTerm(const IberiaInlandConditionInput& in) const;
    double rateDiscountByRoute(const IberiaInlandConditionInput& in) const;
    std::vector<std::string> validate(const IberiaInlandConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
