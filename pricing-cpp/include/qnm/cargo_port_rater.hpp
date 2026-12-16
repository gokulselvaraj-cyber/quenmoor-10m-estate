// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo port inputs as supplied by the quoting front ends.
struct CargoPortInput {
    std::string port_no{};
    std::string cargo_ref{};
    int quantity{};
    std::string peril_code{};
    double gross_amount{};
    std::string port_of_discharge{};
    std::string insured_name{};
    std::string settlement_date{};
    std::string treaty_ref{};
    std::string cargo_class{};
    std::string broker_ref{};
    std::string currency_code{};
};

/// CargoPortRater posts cargo port for the claims handler queue.
class CargoPortRater {
public:
    explicit CargoPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoPortInput& in) const;
    double rateDiscountByClass(const CargoPortInput& in) const;
    double rateLoadingByAge(const CargoPortInput& in) const;
    double rateCommissionByAge(const CargoPortInput& in) const;
    double rateReserveForPeril(const CargoPortInput& in) const;
    double rateReserveByRoute(const CargoPortInput& in) const;
    std::vector<std::string> validate(const CargoPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
