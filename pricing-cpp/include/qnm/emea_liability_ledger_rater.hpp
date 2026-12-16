// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability ledger inputs as supplied by the quoting front ends.
struct EmeaLiabilityLedgerInput {
    std::string ledger_no{};
    std::string liability_ref{};
    bool cancelled_flag{};
    std::string updated_ts{};
    std::string effective_date{};
    double tax_amount{};
    std::string settlement_date{};
    std::string currency_code{};
    std::string status_code{};
    std::string country_code{};
    std::string peril_code{};
    std::string created_by{};
    bool approved_flag{};
    int line_count{};
};

/// EmeaLiabilityLedgerRater flags emea liability ledger so finance can reconcile.
class EmeaLiabilityLedgerRater {
public:
    explicit EmeaLiabilityLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityLedgerInput& in) const;
    double rateDiscountByRoute(const EmeaLiabilityLedgerInput& in) const;
    double rateLevyByAge(const EmeaLiabilityLedgerInput& in) const;
    double rateExcessByClass(const EmeaLiabilityLedgerInput& in) const;
    double rateSurchargeByRoute(const EmeaLiabilityLedgerInput& in) const;
    double rateDiscountByClass(const EmeaLiabilityLedgerInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
