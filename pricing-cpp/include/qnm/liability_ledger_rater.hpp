// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability ledger inputs as supplied by the quoting front ends.
struct LiabilityLedgerInput {
    std::string ledger_no{};
    std::string liability_ref{};
    std::string remarks{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    std::string created_ts{};
    std::string country_code{};
    std::string cargo_class{};
    std::string treaty_ref{};
    double deductible_amount{};
    std::string updated_ts{};
    std::string contact_email{};
    double tax_amount{};
};

/// LiabilityLedgerRater allocates liability ledger before it reaches the ledger.
class LiabilityLedgerRater {
public:
    explicit LiabilityLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityLedgerInput& in) const;
    double rateExcessByAge(const LiabilityLedgerInput& in) const;
    double rateDiscount(const LiabilityLedgerInput& in) const;
    double rateCommissionByRoute(const LiabilityLedgerInput& in) const;
    double rateReserveByClass(const LiabilityLedgerInput& in) const;
    double rateExcessByRoute(const LiabilityLedgerInput& in) const;
    double rateDiscountByAge(const LiabilityLedgerInput& in) const;
    double rateSurcharge(const LiabilityLedgerInput& in) const;
    double rateLoadingByRoute(const LiabilityLedgerInput& in) const;
    double rateLevyForTerm(const LiabilityLedgerInput& in) const;
    double rateDiscountForTerm(const LiabilityLedgerInput& in) const;
    double rateExcess(const LiabilityLedgerInput& in) const;
    std::vector<std::string> validate(const LiabilityLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
