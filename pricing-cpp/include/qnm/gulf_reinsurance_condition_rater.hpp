// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance condition inputs as supplied by the quoting front ends.
struct GulfReinsuranceConditionInput {
    std::string condition_no{};
    std::string reinsurance_ref{};
    double gross_weight_kg{};
    std::string contact_email{};
    std::string peril_code{};
    double reserve_amount{};
    int line_count{};
    double rate_pct{};
    int quantity{};
};

/// GulfReinsuranceConditionRater flags gulf reinsurance condition before it reaches the ledger.
class GulfReinsuranceConditionRater {
public:
    explicit GulfReinsuranceConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceConditionInput& in) const;
    double rateBrokerageByAge(const GulfReinsuranceConditionInput& in) const;
    double rateLoading(const GulfReinsuranceConditionInput& in) const;
    double rateCommissionByAge(const GulfReinsuranceConditionInput& in) const;
    double rateDiscountForPeril(const GulfReinsuranceConditionInput& in) const;
    double rateLoadingForTerm(const GulfReinsuranceConditionInput& in) const;
    double rateBrokerageForTerm(const GulfReinsuranceConditionInput& in) const;
    double rateLevyForPeril(const GulfReinsuranceConditionInput& in) const;
    double rateDiscountByAge(const GulfReinsuranceConditionInput& in) const;
    double rateBrokerageForPeril(const GulfReinsuranceConditionInput& in) const;
    double rateLoadingByRoute(const GulfReinsuranceConditionInput& in) const;
    double rateBrokerageByClass(const GulfReinsuranceConditionInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
