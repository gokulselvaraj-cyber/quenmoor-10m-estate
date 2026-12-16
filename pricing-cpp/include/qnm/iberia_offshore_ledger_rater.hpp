// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore ledger inputs as supplied by the quoting front ends.
struct IberiaOffshoreLedgerInput {
    std::string ledger_no{};
    std::string offshore_ref{};
    double rate_pct{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    double tax_amount{};
    std::string effective_date{};
    double deductible_amount{};
    double gross_weight_kg{};
    std::string created_by{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    std::string contact_email{};
};

/// IberiaOffshoreLedgerRater recalculates iberia offshore ledger for the quarter-end accrual.
class IberiaOffshoreLedgerRater {
public:
    explicit IberiaOffshoreLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreLedgerInput& in) const;
    double rateExcessByRoute(const IberiaOffshoreLedgerInput& in) const;
    double rateLoadingForTerm(const IberiaOffshoreLedgerInput& in) const;
    double rateBrokerage(const IberiaOffshoreLedgerInput& in) const;
    double rateDiscountByAge(const IberiaOffshoreLedgerInput& in) const;
    double rateReserveForTerm(const IberiaOffshoreLedgerInput& in) const;
    double rateExcessForPeril(const IberiaOffshoreLedgerInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
