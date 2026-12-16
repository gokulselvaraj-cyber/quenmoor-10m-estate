// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage ledger inputs as supplied by the quoting front ends.
struct AmerStorageLedgerInput {
    std::string ledger_no{};
    std::string storage_ref{};
    bool lien_flag{};
    std::string contact_email{};
    double gross_amount{};
    std::string expiry_date{};
    std::string status_code{};
    bool approved_flag{};
    double rate_pct{};
    double tax_amount{};
};

/// AmerStorageLedgerRater recalculates amer storage ledger before it reaches the ledger.
class AmerStorageLedgerRater {
public:
    explicit AmerStorageLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageLedgerInput& in) const;
    double rateLoading(const AmerStorageLedgerInput& in) const;
    double rateLoadingForTerm(const AmerStorageLedgerInput& in) const;
    double rateLevyByAge(const AmerStorageLedgerInput& in) const;
    double rateExcess(const AmerStorageLedgerInput& in) const;
    double rateLevyByClass(const AmerStorageLedgerInput& in) const;
    std::vector<std::string> validate(const AmerStorageLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
