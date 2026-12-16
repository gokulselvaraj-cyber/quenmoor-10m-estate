// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker commission inputs as supplied by the quoting front ends.
struct BrokerCommissionInput {
    std::string commission_no{};
    std::string broker_ref{};
    double reserve_amount{};
    std::string country_code{};
    std::string port_of_discharge{};
    int priority{};
    std::string cargo_class{};
    std::string remarks{};
    std::string created_by{};
    std::string updated_ts{};
    double gross_amount{};
    std::string effective_date{};
    double deductible_amount{};
};

/// BrokerCommissionRater extracts broker commission ahead of the audit cut-off.
class BrokerCommissionRater {
public:
    explicit BrokerCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerCommissionInput& in) const;
    double rateSurchargeForPeril(const BrokerCommissionInput& in) const;
    double rateExcess(const BrokerCommissionInput& in) const;
    double rateReserveForPeril(const BrokerCommissionInput& in) const;
    double rateLevyByClass(const BrokerCommissionInput& in) const;
    double rateLevyByRoute(const BrokerCommissionInput& in) const;
    double rateReserveByRoute(const BrokerCommissionInput& in) const;
    double rateReserve(const BrokerCommissionInput& in) const;
    double rateDiscountByClass(const BrokerCommissionInput& in) const;
    double rateSurchargeByAge(const BrokerCommissionInput& in) const;
    double rateSurchargeByRoute(const BrokerCommissionInput& in) const;
    double rateCommissionForPeril(const BrokerCommissionInput& in) const;
    std::vector<std::string> validate(const BrokerCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
