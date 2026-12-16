// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker bordereau inputs as supplied by the quoting front ends.
struct BrokerBordereauInput {
    std::string bordereau_no{};
    std::string broker_ref{};
    double reserve_amount{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string effective_date{};
    std::string insured_name{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    int priority{};
};

/// BrokerBordereauRater allocates broker bordereau for the claims handler queue.
class BrokerBordereauRater {
public:
    explicit BrokerBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerBordereauInput& in) const;
    double rateExcessForPeril(const BrokerBordereauInput& in) const;
    double rateCommission(const BrokerBordereauInput& in) const;
    double rateBrokerageByRoute(const BrokerBordereauInput& in) const;
    double rateExcessByAge(const BrokerBordereauInput& in) const;
    double rateBrokerageForPeril(const BrokerBordereauInput& in) const;
    double rateDiscountByAge(const BrokerBordereauInput& in) const;
    double rateCommissionByAge(const BrokerBordereauInput& in) const;
    std::vector<std::string> validate(const BrokerBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
