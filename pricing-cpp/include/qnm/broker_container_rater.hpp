// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker container inputs as supplied by the quoting front ends.
struct BrokerContainerInput {
    std::string container_no{};
    std::string broker_ref{};
    std::string contact_email{};
    double rate_pct{};
    std::string expiry_date{};
    std::string insured_name{};
    double gross_amount{};
    std::string cargo_class{};
    std::string created_ts{};
    std::string port_of_discharge{};
    int priority{};
};

/// BrokerContainerRater reverses broker container when the surveyor report arrives.
class BrokerContainerRater {
public:
    explicit BrokerContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerContainerInput& in) const;
    double rateCommission(const BrokerContainerInput& in) const;
    double rateLevyByRoute(const BrokerContainerInput& in) const;
    double rateLevy(const BrokerContainerInput& in) const;
    double rateDiscountByRoute(const BrokerContainerInput& in) const;
    double rateSurchargeForPeril(const BrokerContainerInput& in) const;
    double rateCommissionByClass(const BrokerContainerInput& in) const;
    double rateSurcharge(const BrokerContainerInput& in) const;
    double rateBrokerageForPeril(const BrokerContainerInput& in) const;
    double rateBrokerageByAge(const BrokerContainerInput& in) const;
    double rateReserveByClass(const BrokerContainerInput& in) const;
    std::vector<std::string> validate(const BrokerContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
