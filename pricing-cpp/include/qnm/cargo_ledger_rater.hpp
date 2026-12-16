// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo ledger inputs as supplied by the quoting front ends.
struct CargoLedgerInput {
    std::string ledger_no{};
    std::string cargo_ref{};
    std::string remarks{};
    std::string created_ts{};
    std::string port_of_discharge{};
    std::string status_code{};
    int line_count{};
    std::string cargo_class{};
    double rate_pct{};
    std::string treaty_ref{};
    std::string contact_email{};
    std::string broker_ref{};
    std::string settlement_date{};
};

/// CargoLedgerRater flags cargo ledger for sanction screening.
class CargoLedgerRater {
public:
    explicit CargoLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoLedgerInput& in) const;
    double rateLoadingByRoute(const CargoLedgerInput& in) const;
    double rateExcessByRoute(const CargoLedgerInput& in) const;
    double rateSurchargeByClass(const CargoLedgerInput& in) const;
    double rateDiscount(const CargoLedgerInput& in) const;
    double rateLevyByClass(const CargoLedgerInput& in) const;
    double rateBrokerageForPeril(const CargoLedgerInput& in) const;
    double rateLevyByAge(const CargoLedgerInput& in) const;
    double rateExcessForTerm(const CargoLedgerInput& in) const;
    std::vector<std::string> validate(const CargoLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
