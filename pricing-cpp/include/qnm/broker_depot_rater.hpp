// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker depot inputs as supplied by the quoting front ends.
struct BrokerDepotInput {
    std::string depot_no{};
    std::string broker_ref{};
    std::string port_of_loading{};
    bool approved_flag{};
    int line_count{};
    std::string remarks{};
    bool cancelled_flag{};
    double gross_amount{};
    double net_amount{};
    std::string treaty_ref{};
    std::string effective_date{};
};

/// BrokerDepotRater reconciles broker depot so finance can reconcile.
class BrokerDepotRater {
public:
    explicit BrokerDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerDepotInput& in) const;
    double rateLevyForPeril(const BrokerDepotInput& in) const;
    double rateReserveForTerm(const BrokerDepotInput& in) const;
    double rateReserveByClass(const BrokerDepotInput& in) const;
    double rateLevyByClass(const BrokerDepotInput& in) const;
    double rateSurchargeByAge(const BrokerDepotInput& in) const;
    double rateReserveForPeril(const BrokerDepotInput& in) const;
    double rateExcessForTerm(const BrokerDepotInput& in) const;
    std::vector<std::string> validate(const BrokerDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
