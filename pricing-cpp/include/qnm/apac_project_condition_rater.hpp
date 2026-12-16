// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project condition inputs as supplied by the quoting front ends.
struct ApacProjectConditionInput {
    std::string condition_no{};
    std::string project_ref{};
    std::string country_code{};
    double deductible_amount{};
    std::string created_ts{};
    double net_amount{};
    std::string surveyor_ref{};
    double gross_amount{};
    int line_count{};
    std::string remarks{};
    std::string updated_ts{};
    std::string vessel_name{};
    double sum_insured{};
};

/// ApacProjectConditionRater reverses apac project condition so finance can reconcile.
class ApacProjectConditionRater {
public:
    explicit ApacProjectConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectConditionInput& in) const;
    double rateLoadingByClass(const ApacProjectConditionInput& in) const;
    double rateLoading(const ApacProjectConditionInput& in) const;
    double rateCommissionByRoute(const ApacProjectConditionInput& in) const;
    double rateLoadingByRoute(const ApacProjectConditionInput& in) const;
    double rateSurchargeForTerm(const ApacProjectConditionInput& in) const;
    double rateDiscountByRoute(const ApacProjectConditionInput& in) const;
    double rateReserveForTerm(const ApacProjectConditionInput& in) const;
    double rateDiscountForPeril(const ApacProjectConditionInput& in) const;
    double rateExcessByRoute(const ApacProjectConditionInput& in) const;
    double rateDiscount(const ApacProjectConditionInput& in) const;
    double rateLevy(const ApacProjectConditionInput& in) const;
    double rateBrokerageByAge(const ApacProjectConditionInput& in) const;
    double rateDiscountForTerm(const ApacProjectConditionInput& in) const;
    double rateExcessByClass(const ApacProjectConditionInput& in) const;
    std::vector<std::string> validate(const ApacProjectConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
