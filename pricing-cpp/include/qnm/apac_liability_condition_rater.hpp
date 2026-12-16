// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability condition inputs as supplied by the quoting front ends.
struct ApacLiabilityConditionInput {
    std::string condition_no{};
    std::string liability_ref{};
    std::string expiry_date{};
    double gross_weight_kg{};
    double net_amount{};
    int container_count{};
    int quantity{};
    std::string created_by{};
    std::string effective_date{};
};

/// ApacLiabilityConditionRater flags apac liability condition for the quarter-end accrual.
class ApacLiabilityConditionRater {
public:
    explicit ApacLiabilityConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityConditionInput& in) const;
    double rateExcessByAge(const ApacLiabilityConditionInput& in) const;
    double rateCommission(const ApacLiabilityConditionInput& in) const;
    double rateLoadingForPeril(const ApacLiabilityConditionInput& in) const;
    double rateBrokerageByRoute(const ApacLiabilityConditionInput& in) const;
    double rateDiscountForPeril(const ApacLiabilityConditionInput& in) const;
    double rateDiscountByClass(const ApacLiabilityConditionInput& in) const;
    double rateSurchargeByClass(const ApacLiabilityConditionInput& in) const;
    double rateSurcharge(const ApacLiabilityConditionInput& in) const;
    double rateBrokerageForTerm(const ApacLiabilityConditionInput& in) const;
    double rateCommissionByRoute(const ApacLiabilityConditionInput& in) const;
    double rateReserveByAge(const ApacLiabilityConditionInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
