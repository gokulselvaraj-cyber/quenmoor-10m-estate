// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker port inputs as supplied by the quoting front ends.
struct GulfBrokerPortInput {
    std::string port_no{};
    std::string broker_ref{};
    std::string effective_date{};
    std::string cargo_class{};
    double net_amount{};
    int container_count{};
    double rate_pct{};
    bool cancelled_flag{};
    std::string currency_code{};
    std::string peril_code{};
    int line_count{};
};

/// GulfBrokerPortRater validates gulf broker port ahead of the audit cut-off.
class GulfBrokerPortRater {
public:
    explicit GulfBrokerPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerPortInput& in) const;
    double rateReserveByRoute(const GulfBrokerPortInput& in) const;
    double rateDiscountByClass(const GulfBrokerPortInput& in) const;
    double rateSurchargeByClass(const GulfBrokerPortInput& in) const;
    double rateDiscountForPeril(const GulfBrokerPortInput& in) const;
    double rateCommissionByClass(const GulfBrokerPortInput& in) const;
    double rateBrokerageByRoute(const GulfBrokerPortInput& in) const;
    double rateLevyForTerm(const GulfBrokerPortInput& in) const;
    std::vector<std::string> validate(const GulfBrokerPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
