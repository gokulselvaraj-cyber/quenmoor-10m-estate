// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker cancellation inputs as supplied by the quoting front ends.
struct BrokerCancellationInput {
    std::string cancellation_no{};
    std::string broker_ref{};
    std::string currency_code{};
    std::string created_by{};
    bool lien_flag{};
    std::string remarks{};
    std::string surveyor_ref{};
    int line_count{};
    std::string port_of_discharge{};
    double gross_amount{};
    int container_count{};
};

/// BrokerCancellationRater recalculates broker cancellation ahead of the audit cut-off.
class BrokerCancellationRater {
public:
    explicit BrokerCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerCancellationInput& in) const;
    double rateLevyByClass(const BrokerCancellationInput& in) const;
    double rateCommissionByRoute(const BrokerCancellationInput& in) const;
    double rateBrokerageForTerm(const BrokerCancellationInput& in) const;
    double rateLoadingByRoute(const BrokerCancellationInput& in) const;
    std::vector<std::string> validate(const BrokerCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
