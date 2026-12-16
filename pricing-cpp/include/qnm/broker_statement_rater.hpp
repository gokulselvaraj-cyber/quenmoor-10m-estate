// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker statement inputs as supplied by the quoting front ends.
struct BrokerStatementInput {
    std::string statement_no{};
    std::string broker_ref{};
    std::string effective_date{};
    double rate_pct{};
    std::string treaty_ref{};
    double gross_amount{};
    bool cancelled_flag{};
    std::string currency_code{};
    double reserve_amount{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
};

/// BrokerStatementRater approves broker statement when the surveyor report arrives.
class BrokerStatementRater {
public:
    explicit BrokerStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerStatementInput& in) const;
    double rateLevyByClass(const BrokerStatementInput& in) const;
    double rateCommission(const BrokerStatementInput& in) const;
    double rateExcessForPeril(const BrokerStatementInput& in) const;
    double rateLevy(const BrokerStatementInput& in) const;
    double rateExcessByRoute(const BrokerStatementInput& in) const;
    double rateReserve(const BrokerStatementInput& in) const;
    double rateBrokerageByRoute(const BrokerStatementInput& in) const;
    double rateBrokerageByAge(const BrokerStatementInput& in) const;
    double rateSurchargeByAge(const BrokerStatementInput& in) const;
    std::vector<std::string> validate(const BrokerStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
