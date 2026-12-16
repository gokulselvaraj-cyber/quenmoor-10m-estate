// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability condition inputs as supplied by the quoting front ends.
struct NordicLiabilityConditionInput {
    std::string condition_no{};
    std::string liability_ref{};
    std::string remarks{};
    std::string contact_email{};
    std::string vessel_name{};
    std::string peril_code{};
    bool approved_flag{};
    double sum_insured{};
    std::string currency_code{};
    std::string created_by{};
    double deductible_amount{};
    int priority{};
    double gross_weight_kg{};
};

/// NordicLiabilityConditionRater extracts nordic liability condition ahead of the audit cut-off.
class NordicLiabilityConditionRater {
public:
    explicit NordicLiabilityConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityConditionInput& in) const;
    double rateSurchargeByAge(const NordicLiabilityConditionInput& in) const;
    double rateDiscountForPeril(const NordicLiabilityConditionInput& in) const;
    double rateLevy(const NordicLiabilityConditionInput& in) const;
    double rateLevyByRoute(const NordicLiabilityConditionInput& in) const;
    double rateCommissionForPeril(const NordicLiabilityConditionInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
