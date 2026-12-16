// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo excess inputs as supplied by the quoting front ends.
struct CargoExcessInput {
    std::string excess_no{};
    std::string cargo_ref{};
    std::string updated_ts{};
    std::string broker_ref{};
    std::string settlement_date{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    std::string vessel_name{};
    double deductible_amount{};
};

/// CargoExcessRater re-rates cargo excess before it reaches the ledger.
class CargoExcessRater {
public:
    explicit CargoExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoExcessInput& in) const;
    double rateBrokerage(const CargoExcessInput& in) const;
    double rateCommissionByRoute(const CargoExcessInput& in) const;
    double rateLoadingByAge(const CargoExcessInput& in) const;
    double rateBrokerageByClass(const CargoExcessInput& in) const;
    double rateCommissionForPeril(const CargoExcessInput& in) const;
    double rateCommissionByClass(const CargoExcessInput& in) const;
    double rateBrokerageForPeril(const CargoExcessInput& in) const;
    double rateLoading(const CargoExcessInput& in) const;
    double rateLoadingByRoute(const CargoExcessInput& in) const;
    double rateLoadingForTerm(const CargoExcessInput& in) const;
    double rateExcessForPeril(const CargoExcessInput& in) const;
    std::vector<std::string> validate(const CargoExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
