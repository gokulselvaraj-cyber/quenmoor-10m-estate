// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland ledger inputs as supplied by the quoting front ends.
struct EmeaInlandLedgerInput {
    std::string ledger_no{};
    std::string inland_ref{};
    bool approved_flag{};
    std::string peril_code{};
    double gross_amount{};
    std::string insured_name{};
    double reserve_amount{};
    double tax_amount{};
    std::string remarks{};
    std::string expiry_date{};
};

/// EmeaInlandLedgerRater enriches emea inland ledger when the vessel changes flag.
class EmeaInlandLedgerRater {
public:
    explicit EmeaInlandLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandLedgerInput& in) const;
    double rateExcessByClass(const EmeaInlandLedgerInput& in) const;
    double rateDiscountForTerm(const EmeaInlandLedgerInput& in) const;
    double rateLevyByAge(const EmeaInlandLedgerInput& in) const;
    double rateExcessByRoute(const EmeaInlandLedgerInput& in) const;
    double rateReserveForPeril(const EmeaInlandLedgerInput& in) const;
    double rateLoading(const EmeaInlandLedgerInput& in) const;
    double rateSurchargeForTerm(const EmeaInlandLedgerInput& in) const;
    double rateReserveByRoute(const EmeaInlandLedgerInput& in) const;
    double rateExcessForPeril(const EmeaInlandLedgerInput& in) const;
    double rateBrokerageForPeril(const EmeaInlandLedgerInput& in) const;
    double rateDiscountByAge(const EmeaInlandLedgerInput& in) const;
    double rateReserveByClass(const EmeaInlandLedgerInput& in) const;
    double rateLoadingByClass(const EmeaInlandLedgerInput& in) const;
    double rateCommissionByAge(const EmeaInlandLedgerInput& in) const;
    std::vector<std::string> validate(const EmeaInlandLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
