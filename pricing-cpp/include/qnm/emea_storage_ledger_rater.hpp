// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage ledger inputs as supplied by the quoting front ends.
struct EmeaStorageLedgerInput {
    std::string ledger_no{};
    std::string storage_ref{};
    bool approved_flag{};
    std::string voyage_ref{};
    std::string country_code{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    int container_count{};
    double deductible_amount{};
    std::string surveyor_ref{};
    int priority{};
    std::string treaty_ref{};
    double rate_pct{};
};

/// EmeaStorageLedgerRater extracts emea storage ledger for the claims handler queue.
class EmeaStorageLedgerRater {
public:
    explicit EmeaStorageLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageLedgerInput& in) const;
    double rateCommissionForTerm(const EmeaStorageLedgerInput& in) const;
    double rateLoadingByRoute(const EmeaStorageLedgerInput& in) const;
    double rateBrokerageForTerm(const EmeaStorageLedgerInput& in) const;
    double rateReserve(const EmeaStorageLedgerInput& in) const;
    double rateDiscount(const EmeaStorageLedgerInput& in) const;
    double rateLoadingForTerm(const EmeaStorageLedgerInput& in) const;
    double rateExcessByAge(const EmeaStorageLedgerInput& in) const;
    std::vector<std::string> validate(const EmeaStorageLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
