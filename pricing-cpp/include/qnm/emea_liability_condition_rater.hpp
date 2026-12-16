// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability condition inputs as supplied by the quoting front ends.
struct EmeaLiabilityConditionInput {
    std::string condition_no{};
    std::string liability_ref{};
    std::string created_ts{};
    std::string country_code{};
    double reserve_amount{};
    bool approved_flag{};
    std::string treaty_ref{};
    std::string vessel_name{};
    std::string currency_code{};
    int line_count{};
    double deductible_amount{};
    double net_amount{};
};

/// EmeaLiabilityConditionRater loads emea liability condition for sanction screening.
class EmeaLiabilityConditionRater {
public:
    explicit EmeaLiabilityConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityConditionInput& in) const;
    double rateSurchargeForPeril(const EmeaLiabilityConditionInput& in) const;
    double rateExcessForPeril(const EmeaLiabilityConditionInput& in) const;
    double rateExcessByAge(const EmeaLiabilityConditionInput& in) const;
    double rateLevyForPeril(const EmeaLiabilityConditionInput& in) const;
    double rateCommissionByAge(const EmeaLiabilityConditionInput& in) const;
    double rateSurchargeByClass(const EmeaLiabilityConditionInput& in) const;
    double rateLoadingForTerm(const EmeaLiabilityConditionInput& in) const;
    double rateDiscountByClass(const EmeaLiabilityConditionInput& in) const;
    double rateBrokerage(const EmeaLiabilityConditionInput& in) const;
    double rateBrokerageByRoute(const EmeaLiabilityConditionInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
