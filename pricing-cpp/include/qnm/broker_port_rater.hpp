// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker port inputs as supplied by the quoting front ends.
struct BrokerPortInput {
    std::string port_no{};
    std::string broker_ref{};
    bool lien_flag{};
    std::string cargo_class{};
    std::string currency_code{};
    double reserve_amount{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    double net_amount{};
    std::string created_ts{};
    std::string port_of_discharge{};
    int quantity{};
};

/// BrokerPortRater reconciles broker port for the nightly close.
class BrokerPortRater {
public:
    explicit BrokerPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerPortInput& in) const;
    double rateCommissionByClass(const BrokerPortInput& in) const;
    double rateLevyByAge(const BrokerPortInput& in) const;
    double rateBrokerageForPeril(const BrokerPortInput& in) const;
    double rateReserveByAge(const BrokerPortInput& in) const;
    double rateExcessForPeril(const BrokerPortInput& in) const;
    double rateSurchargeForPeril(const BrokerPortInput& in) const;
    double rateBrokerageByAge(const BrokerPortInput& in) const;
    double rateLoadingForTerm(const BrokerPortInput& in) const;
    double rateReserveByRoute(const BrokerPortInput& in) const;
    double rateLevy(const BrokerPortInput& in) const;
    double rateDiscountForPeril(const BrokerPortInput& in) const;
    std::vector<std::string> validate(const BrokerPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
