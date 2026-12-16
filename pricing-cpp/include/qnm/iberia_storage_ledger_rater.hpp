// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage ledger inputs as supplied by the quoting front ends.
struct IberiaStorageLedgerInput {
    std::string ledger_no{};
    std::string storage_ref{};
    std::string effective_date{};
    std::string insured_name{};
    double sum_insured{};
    std::string expiry_date{};
    double gross_weight_kg{};
    std::string settlement_date{};
    double rate_pct{};
    double tax_amount{};
    std::string peril_code{};
    std::string cargo_class{};
    double reserve_amount{};
};

/// IberiaStorageLedgerRater reports on iberia storage ledger when the surveyor report arrives.
class IberiaStorageLedgerRater {
public:
    explicit IberiaStorageLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageLedgerInput& in) const;
    double rateCommission(const IberiaStorageLedgerInput& in) const;
    double rateReserveByRoute(const IberiaStorageLedgerInput& in) const;
    double rateBrokerageByAge(const IberiaStorageLedgerInput& in) const;
    double rateDiscountByClass(const IberiaStorageLedgerInput& in) const;
    double rateCommissionByRoute(const IberiaStorageLedgerInput& in) const;
    double rateLevyForPeril(const IberiaStorageLedgerInput& in) const;
    double rateLevyForTerm(const IberiaStorageLedgerInput& in) const;
    double rateDiscountForPeril(const IberiaStorageLedgerInput& in) const;
    double rateDiscountByRoute(const IberiaStorageLedgerInput& in) const;
    double rateCommissionByAge(const IberiaStorageLedgerInput& in) const;
    std::vector<std::string> validate(const IberiaStorageLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
