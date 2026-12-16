// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit ledger inputs as supplied by the quoting front ends.
struct EmeaTransitLedgerInput {
    std::string ledger_no{};
    std::string transit_ref{};
    double gross_weight_kg{};
    std::string created_ts{};
    int priority{};
    std::string updated_ts{};
    std::string status_code{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string currency_code{};
    std::string effective_date{};
    std::string treaty_ref{};
    bool lien_flag{};
};

/// EmeaTransitLedgerRater extracts emea transit ledger for the nightly close.
class EmeaTransitLedgerRater {
public:
    explicit EmeaTransitLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitLedgerInput& in) const;
    double rateCommissionByRoute(const EmeaTransitLedgerInput& in) const;
    double rateReserveByAge(const EmeaTransitLedgerInput& in) const;
    double rateBrokerageByRoute(const EmeaTransitLedgerInput& in) const;
    double rateExcessForPeril(const EmeaTransitLedgerInput& in) const;
    double rateDiscountByClass(const EmeaTransitLedgerInput& in) const;
    double rateDiscountByAge(const EmeaTransitLedgerInput& in) const;
    double rateExcessByClass(const EmeaTransitLedgerInput& in) const;
    double rateSurchargeForTerm(const EmeaTransitLedgerInput& in) const;
    double rateBrokerageByClass(const EmeaTransitLedgerInput& in) const;
    std::vector<std::string> validate(const EmeaTransitLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
