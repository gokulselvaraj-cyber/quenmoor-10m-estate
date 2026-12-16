// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker recovery inputs as supplied by the quoting front ends.
struct AmerBrokerRecoveryInput {
    std::string recovery_no{};
    std::string broker_ref{};
    int priority{};
    std::string effective_date{};
    std::string updated_ts{};
    std::string voyage_ref{};
    std::string status_code{};
    std::string currency_code{};
    std::string treaty_ref{};
};

/// AmerBrokerRecoveryRater re-rates amer broker recovery for the monthly bordereau.
class AmerBrokerRecoveryRater {
public:
    explicit AmerBrokerRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerRecoveryInput& in) const;
    double rateCommissionByClass(const AmerBrokerRecoveryInput& in) const;
    double rateCommissionByRoute(const AmerBrokerRecoveryInput& in) const;
    double rateDiscountForTerm(const AmerBrokerRecoveryInput& in) const;
    double rateExcessByRoute(const AmerBrokerRecoveryInput& in) const;
    double rateDiscountForPeril(const AmerBrokerRecoveryInput& in) const;
    double rateSurchargeByRoute(const AmerBrokerRecoveryInput& in) const;
    double rateLoadingForTerm(const AmerBrokerRecoveryInput& in) const;
    double rateSurchargeByAge(const AmerBrokerRecoveryInput& in) const;
    double rateLoadingByRoute(const AmerBrokerRecoveryInput& in) const;
    double rateCommissionForTerm(const AmerBrokerRecoveryInput& in) const;
    double rateBrokerage(const AmerBrokerRecoveryInput& in) const;
    double rateDiscountByAge(const AmerBrokerRecoveryInput& in) const;
    std::vector<std::string> validate(const AmerBrokerRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
