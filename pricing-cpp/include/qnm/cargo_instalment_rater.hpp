// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo instalment inputs as supplied by the quoting front ends.
struct CargoInstalmentInput {
    std::string instalment_no{};
    std::string cargo_ref{};
    std::string cargo_class{};
    bool cancelled_flag{};
    std::string settlement_date{};
    std::string expiry_date{};
    std::string status_code{};
    std::string surveyor_ref{};
    bool approved_flag{};
    std::string created_by{};
    int quantity{};
    double gross_weight_kg{};
    double rate_pct{};
    std::string port_of_discharge{};
};

/// CargoInstalmentRater flags cargo instalment before it reaches the ledger.
class CargoInstalmentRater {
public:
    explicit CargoInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoInstalmentInput& in) const;
    double rateSurcharge(const CargoInstalmentInput& in) const;
    double rateBrokerageByClass(const CargoInstalmentInput& in) const;
    double rateLevyByRoute(const CargoInstalmentInput& in) const;
    double rateExcessByAge(const CargoInstalmentInput& in) const;
    std::vector<std::string> validate(const CargoInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
