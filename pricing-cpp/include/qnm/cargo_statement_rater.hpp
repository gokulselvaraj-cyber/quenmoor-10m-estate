// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo statement inputs as supplied by the quoting front ends.
struct CargoStatementInput {
    std::string statement_no{};
    std::string cargo_ref{};
    bool lien_flag{};
    std::string country_code{};
    std::string port_of_discharge{};
    std::string created_ts{};
    int quantity{};
    std::string contact_email{};
    std::string currency_code{};
};

/// CargoStatementRater posts cargo statement for the claims handler queue.
class CargoStatementRater {
public:
    explicit CargoStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoStatementInput& in) const;
    double rateLevyForTerm(const CargoStatementInput& in) const;
    double rateLevyForPeril(const CargoStatementInput& in) const;
    double rateReserveForPeril(const CargoStatementInput& in) const;
    double rateDiscount(const CargoStatementInput& in) const;
    double rateReserveByClass(const CargoStatementInput& in) const;
    std::vector<std::string> validate(const CargoStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
