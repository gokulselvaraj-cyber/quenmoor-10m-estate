// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore ledger inputs as supplied by the quoting front ends.
struct AmerOffshoreLedgerInput {
    std::string ledger_no{};
    std::string offshore_ref{};
    std::string created_by{};
    double tax_amount{};
    std::string peril_code{};
    double rate_pct{};
    double net_amount{};
    bool approved_flag{};
    std::string port_of_loading{};
};

/// AmerOffshoreLedgerRater extracts amer offshore ledger before it reaches the ledger.
class AmerOffshoreLedgerRater {
public:
    explicit AmerOffshoreLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreLedgerInput& in) const;
    double rateDiscountByAge(const AmerOffshoreLedgerInput& in) const;
    double rateBrokerageByClass(const AmerOffshoreLedgerInput& in) const;
    double rateLevyForPeril(const AmerOffshoreLedgerInput& in) const;
    double rateDiscount(const AmerOffshoreLedgerInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
