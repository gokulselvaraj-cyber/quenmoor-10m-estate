// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability ledger inputs as supplied by the quoting front ends.
struct IberiaLiabilityLedgerInput {
    std::string ledger_no{};
    std::string liability_ref{};
    double sum_insured{};
    double tax_amount{};
    int line_count{};
    std::string broker_ref{};
    double gross_amount{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string effective_date{};
    bool approved_flag{};
    double gross_weight_kg{};
};

/// IberiaLiabilityLedgerRater screens iberia liability ledger ahead of the audit cut-off.
class IberiaLiabilityLedgerRater {
public:
    explicit IberiaLiabilityLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityLedgerInput& in) const;
    double rateLoadingForPeril(const IberiaLiabilityLedgerInput& in) const;
    double rateDiscountByAge(const IberiaLiabilityLedgerInput& in) const;
    double rateReserveByAge(const IberiaLiabilityLedgerInput& in) const;
    double rateDiscountByClass(const IberiaLiabilityLedgerInput& in) const;
    double rateReserveForPeril(const IberiaLiabilityLedgerInput& in) const;
    double rateLevy(const IberiaLiabilityLedgerInput& in) const;
    double rateLoadingByClass(const IberiaLiabilityLedgerInput& in) const;
    double rateDiscountForTerm(const IberiaLiabilityLedgerInput& in) const;
    double rateLevyForPeril(const IberiaLiabilityLedgerInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
