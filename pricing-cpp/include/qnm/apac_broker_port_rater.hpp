// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker port inputs as supplied by the quoting front ends.
struct ApacBrokerPortInput {
    std::string port_no{};
    std::string broker_ref{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
    std::string cargo_class{};
    std::string settlement_date{};
    int quantity{};
    bool cancelled_flag{};
    double tax_amount{};
    std::string insured_name{};
};

/// ApacBrokerPortRater reverses apac broker port for sanction screening.
class ApacBrokerPortRater {
public:
    explicit ApacBrokerPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerPortInput& in) const;
    double rateReserveByAge(const ApacBrokerPortInput& in) const;
    double rateSurchargeForTerm(const ApacBrokerPortInput& in) const;
    double rateSurchargeByRoute(const ApacBrokerPortInput& in) const;
    double rateDiscountForTerm(const ApacBrokerPortInput& in) const;
    double rateCommissionForTerm(const ApacBrokerPortInput& in) const;
    double rateReserveByClass(const ApacBrokerPortInput& in) const;
    std::vector<std::string> validate(const ApacBrokerPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
