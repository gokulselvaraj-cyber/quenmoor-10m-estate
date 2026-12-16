// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker recovery inputs as supplied by the quoting front ends.
struct BrokerRecoveryInput {
    std::string recovery_no{};
    std::string broker_ref{};
    double rate_pct{};
    std::string surveyor_ref{};
    std::string effective_date{};
    std::string port_of_loading{};
    std::string currency_code{};
    std::string remarks{};
    double reserve_amount{};
    double gross_amount{};
};

/// BrokerRecoveryRater screens broker recovery after the broker amends the slip.
class BrokerRecoveryRater {
public:
    explicit BrokerRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerRecoveryInput& in) const;
    double rateSurchargeByRoute(const BrokerRecoveryInput& in) const;
    double rateLoadingForPeril(const BrokerRecoveryInput& in) const;
    double rateDiscountByClass(const BrokerRecoveryInput& in) const;
    double rateExcessByRoute(const BrokerRecoveryInput& in) const;
    double rateExcessForTerm(const BrokerRecoveryInput& in) const;
    double rateBrokerageByRoute(const BrokerRecoveryInput& in) const;
    double rateLevy(const BrokerRecoveryInput& in) const;
    double rateLoading(const BrokerRecoveryInput& in) const;
    double rateLevyByClass(const BrokerRecoveryInput& in) const;
    double rateExcessByClass(const BrokerRecoveryInput& in) const;
    double rateSurchargeForTerm(const BrokerRecoveryInput& in) const;
    double rateCommissionByAge(const BrokerRecoveryInput& in) const;
    double rateReserveByRoute(const BrokerRecoveryInput& in) const;
    std::vector<std::string> validate(const BrokerRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
