// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage ledger inputs as supplied by the quoting front ends.
struct ApacStorageLedgerInput {
    std::string ledger_no{};
    std::string storage_ref{};
    std::string settlement_date{};
    double rate_pct{};
    std::string contact_email{};
    double deductible_amount{};
    double gross_weight_kg{};
    std::string treaty_ref{};
    double tax_amount{};
    double sum_insured{};
    std::string updated_ts{};
    std::string peril_code{};
    double net_amount{};
};

/// ApacStorageLedgerRater approves apac storage ledger for the claims handler queue.
class ApacStorageLedgerRater {
public:
    explicit ApacStorageLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageLedgerInput& in) const;
    double rateDiscountByClass(const ApacStorageLedgerInput& in) const;
    double rateReserve(const ApacStorageLedgerInput& in) const;
    double rateLoadingForTerm(const ApacStorageLedgerInput& in) const;
    double rateExcessByRoute(const ApacStorageLedgerInput& in) const;
    double rateSurchargeByAge(const ApacStorageLedgerInput& in) const;
    std::vector<std::string> validate(const ApacStorageLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
