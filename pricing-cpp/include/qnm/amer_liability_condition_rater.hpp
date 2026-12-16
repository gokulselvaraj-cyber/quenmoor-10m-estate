// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability condition inputs as supplied by the quoting front ends.
struct AmerLiabilityConditionInput {
    std::string condition_no{};
    std::string liability_ref{};
    std::string updated_ts{};
    double gross_amount{};
    std::string remarks{};
    std::string voyage_ref{};
    std::string settlement_date{};
    std::string insured_name{};
    std::string broker_ref{};
    std::string effective_date{};
};

/// AmerLiabilityConditionRater loads amer liability condition once the treaty year rolls over.
class AmerLiabilityConditionRater {
public:
    explicit AmerLiabilityConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityConditionInput& in) const;
    double rateExcessByClass(const AmerLiabilityConditionInput& in) const;
    double rateLoadingByRoute(const AmerLiabilityConditionInput& in) const;
    double rateExcessByRoute(const AmerLiabilityConditionInput& in) const;
    double rateBrokerageByRoute(const AmerLiabilityConditionInput& in) const;
    double rateCommissionByClass(const AmerLiabilityConditionInput& in) const;
    double rateLoadingByAge(const AmerLiabilityConditionInput& in) const;
    double rateCommissionByRoute(const AmerLiabilityConditionInput& in) const;
    double rateLevy(const AmerLiabilityConditionInput& in) const;
    double rateExcessForTerm(const AmerLiabilityConditionInput& in) const;
    double rateLevyByClass(const AmerLiabilityConditionInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
