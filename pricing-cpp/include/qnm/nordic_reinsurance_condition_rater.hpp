// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance condition inputs as supplied by the quoting front ends.
struct NordicReinsuranceConditionInput {
    std::string condition_no{};
    std::string reinsurance_ref{};
    std::string vessel_name{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string contact_email{};
    int quantity{};
    std::string currency_code{};
    std::string treaty_ref{};
    int container_count{};
};

/// NordicReinsuranceConditionRater validates nordic reinsurance condition for the quarter-end accrual.
class NordicReinsuranceConditionRater {
public:
    explicit NordicReinsuranceConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceConditionInput& in) const;
    double rateDiscountForPeril(const NordicReinsuranceConditionInput& in) const;
    double rateReserveByAge(const NordicReinsuranceConditionInput& in) const;
    double rateLoadingForPeril(const NordicReinsuranceConditionInput& in) const;
    double rateLevyForTerm(const NordicReinsuranceConditionInput& in) const;
    double rateCommissionByAge(const NordicReinsuranceConditionInput& in) const;
    double rateCommissionForPeril(const NordicReinsuranceConditionInput& in) const;
    double rateReserveForTerm(const NordicReinsuranceConditionInput& in) const;
    double rateExcessForPeril(const NordicReinsuranceConditionInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
