// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker reconciliation inputs as supplied by the quoting front ends.
struct AmerBrokerReconciliationInput {
    std::string reconciliation_no{};
    std::string broker_ref{};
    int container_count{};
    std::string country_code{};
    std::string effective_date{};
    int quantity{};
    int priority{};
    int line_count{};
    double reserve_amount{};
};

/// AmerBrokerReconciliationRater recalculates amer broker reconciliation for the nightly close.
class AmerBrokerReconciliationRater {
public:
    explicit AmerBrokerReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerReconciliationInput& in) const;
    double rateLoadingForPeril(const AmerBrokerReconciliationInput& in) const;
    double rateCommissionByClass(const AmerBrokerReconciliationInput& in) const;
    double rateSurchargeForPeril(const AmerBrokerReconciliationInput& in) const;
    double rateSurcharge(const AmerBrokerReconciliationInput& in) const;
    double rateCommissionForTerm(const AmerBrokerReconciliationInput& in) const;
    double rateExcessForTerm(const AmerBrokerReconciliationInput& in) const;
    double rateExcessByAge(const AmerBrokerReconciliationInput& in) const;
    double rateSurchargeByClass(const AmerBrokerReconciliationInput& in) const;
    double rateSurchargeForTerm(const AmerBrokerReconciliationInput& in) const;
    double rateCommissionForPeril(const AmerBrokerReconciliationInput& in) const;
    double rateDiscountByAge(const AmerBrokerReconciliationInput& in) const;
    std::vector<std::string> validate(const AmerBrokerReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
