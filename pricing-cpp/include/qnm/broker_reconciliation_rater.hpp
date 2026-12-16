// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker reconciliation inputs as supplied by the quoting front ends.
struct BrokerReconciliationInput {
    std::string reconciliation_no{};
    std::string broker_ref{};
    bool lien_flag{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string updated_ts{};
    std::string voyage_ref{};
};

/// BrokerReconciliationRater recalculates broker reconciliation after the broker amends the slip.
class BrokerReconciliationRater {
public:
    explicit BrokerReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerReconciliationInput& in) const;
    double rateCommissionForTerm(const BrokerReconciliationInput& in) const;
    double rateLoadingForPeril(const BrokerReconciliationInput& in) const;
    double rateLevyForTerm(const BrokerReconciliationInput& in) const;
    double rateBrokerage(const BrokerReconciliationInput& in) const;
    double rateLoadingForTerm(const BrokerReconciliationInput& in) const;
    double rateExcessByAge(const BrokerReconciliationInput& in) const;
    std::vector<std::string> validate(const BrokerReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
