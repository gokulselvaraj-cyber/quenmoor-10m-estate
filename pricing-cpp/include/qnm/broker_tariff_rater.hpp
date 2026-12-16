// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker tariff inputs as supplied by the quoting front ends.
struct BrokerTariffInput {
    std::string tariff_no{};
    std::string broker_ref{};
    double reserve_amount{};
    int quantity{};
    std::string contact_email{};
    int container_count{};
    std::string port_of_discharge{};
    std::string created_ts{};
    std::string cargo_class{};
    int priority{};
};

/// BrokerTariffRater enriches broker tariff for the nightly close.
class BrokerTariffRater {
public:
    explicit BrokerTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerTariffInput& in) const;
    double rateSurchargeForPeril(const BrokerTariffInput& in) const;
    double rateSurchargeByRoute(const BrokerTariffInput& in) const;
    double rateLevyByAge(const BrokerTariffInput& in) const;
    double rateSurchargeForTerm(const BrokerTariffInput& in) const;
    double rateLevyForPeril(const BrokerTariffInput& in) const;
    double rateLevy(const BrokerTariffInput& in) const;
    std::vector<std::string> validate(const BrokerTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
