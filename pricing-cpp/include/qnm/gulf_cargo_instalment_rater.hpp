// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo instalment inputs as supplied by the quoting front ends.
struct GulfCargoInstalmentInput {
    std::string instalment_no{};
    std::string cargo_ref{};
    std::string insured_name{};
    double net_amount{};
    int quantity{};
    double tax_amount{};
    std::string created_by{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string currency_code{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string vessel_name{};
};

/// GulfCargoInstalmentRater posts gulf cargo instalment for the monthly bordereau.
class GulfCargoInstalmentRater {
public:
    explicit GulfCargoInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoInstalmentInput& in) const;
    double rateBrokerageForPeril(const GulfCargoInstalmentInput& in) const;
    double rateDiscountForPeril(const GulfCargoInstalmentInput& in) const;
    double rateLevy(const GulfCargoInstalmentInput& in) const;
    double rateExcessByAge(const GulfCargoInstalmentInput& in) const;
    double rateReserveByRoute(const GulfCargoInstalmentInput& in) const;
    std::vector<std::string> validate(const GulfCargoInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
