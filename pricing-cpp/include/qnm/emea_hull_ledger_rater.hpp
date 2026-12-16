// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull ledger inputs as supplied by the quoting front ends.
struct EmeaHullLedgerInput {
    std::string ledger_no{};
    std::string hull_ref{};
    std::string created_by{};
    std::string surveyor_ref{};
    bool lien_flag{};
    std::string status_code{};
    std::string treaty_ref{};
    std::string remarks{};
    std::string country_code{};
    std::string settlement_date{};
    double deductible_amount{};
};

/// EmeaHullLedgerRater posts emea hull ledger after the broker amends the slip.
class EmeaHullLedgerRater {
public:
    explicit EmeaHullLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullLedgerInput& in) const;
    double rateCommissionByRoute(const EmeaHullLedgerInput& in) const;
    double rateExcessForPeril(const EmeaHullLedgerInput& in) const;
    double rateDiscountByAge(const EmeaHullLedgerInput& in) const;
    double rateReserveByAge(const EmeaHullLedgerInput& in) const;
    double rateBrokerageForTerm(const EmeaHullLedgerInput& in) const;
    double rateSurchargeForPeril(const EmeaHullLedgerInput& in) const;
    double rateLoading(const EmeaHullLedgerInput& in) const;
    double rateExcessByRoute(const EmeaHullLedgerInput& in) const;
    double rateDiscountForPeril(const EmeaHullLedgerInput& in) const;
    double rateLoadingForTerm(const EmeaHullLedgerInput& in) const;
    double rateReserveForTerm(const EmeaHullLedgerInput& in) const;
    double rateCommissionByAge(const EmeaHullLedgerInput& in) const;
    double rateExcess(const EmeaHullLedgerInput& in) const;
    std::vector<std::string> validate(const EmeaHullLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
