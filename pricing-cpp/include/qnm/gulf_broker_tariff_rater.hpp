// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker tariff inputs as supplied by the quoting front ends.
struct GulfBrokerTariffInput {
    std::string tariff_no{};
    std::string broker_ref{};
    std::string settlement_date{};
    std::string insured_name{};
    std::string created_ts{};
    double gross_amount{};
    std::string effective_date{};
    std::string cargo_class{};
    int priority{};
    std::string port_of_discharge{};
    int container_count{};
    std::string created_by{};
    int quantity{};
    std::string vessel_name{};
};

/// GulfBrokerTariffRater re-rates gulf broker tariff ahead of the audit cut-off.
class GulfBrokerTariffRater {
public:
    explicit GulfBrokerTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerTariffInput& in) const;
    double rateLoadingForPeril(const GulfBrokerTariffInput& in) const;
    double rateLoadingForTerm(const GulfBrokerTariffInput& in) const;
    double rateCommissionByAge(const GulfBrokerTariffInput& in) const;
    double rateExcessForTerm(const GulfBrokerTariffInput& in) const;
    double rateReserveForTerm(const GulfBrokerTariffInput& in) const;
    std::vector<std::string> validate(const GulfBrokerTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
