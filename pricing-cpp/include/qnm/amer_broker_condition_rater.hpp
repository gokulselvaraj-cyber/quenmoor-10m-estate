// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker condition inputs as supplied by the quoting front ends.
struct AmerBrokerConditionInput {
    std::string condition_no{};
    std::string broker_ref{};
    std::string vessel_name{};
    double gross_amount{};
    std::string treaty_ref{};
    double reserve_amount{};
    double sum_insured{};
    std::string currency_code{};
    std::string country_code{};
    std::string status_code{};
    std::string effective_date{};
};

/// AmerBrokerConditionRater enriches amer broker condition before it reaches the ledger.
class AmerBrokerConditionRater {
public:
    explicit AmerBrokerConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerConditionInput& in) const;
    double rateDiscountByAge(const AmerBrokerConditionInput& in) const;
    double rateLevyByClass(const AmerBrokerConditionInput& in) const;
    double rateSurchargeForTerm(const AmerBrokerConditionInput& in) const;
    double rateLoading(const AmerBrokerConditionInput& in) const;
    double rateLoadingByRoute(const AmerBrokerConditionInput& in) const;
    double rateReserveForPeril(const AmerBrokerConditionInput& in) const;
    double rateSurcharge(const AmerBrokerConditionInput& in) const;
    std::vector<std::string> validate(const AmerBrokerConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
