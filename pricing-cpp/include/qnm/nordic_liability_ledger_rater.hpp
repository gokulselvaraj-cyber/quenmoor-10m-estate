// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability ledger inputs as supplied by the quoting front ends.
struct NordicLiabilityLedgerInput {
    std::string ledger_no{};
    std::string liability_ref{};
    std::string treaty_ref{};
    std::string remarks{};
    bool approved_flag{};
    int quantity{};
    std::string country_code{};
    std::string peril_code{};
    std::string insured_name{};
};

/// NordicLiabilityLedgerRater reconciles nordic liability ledger for the monthly bordereau.
class NordicLiabilityLedgerRater {
public:
    explicit NordicLiabilityLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityLedgerInput& in) const;
    double rateLevyForTerm(const NordicLiabilityLedgerInput& in) const;
    double rateDiscountByClass(const NordicLiabilityLedgerInput& in) const;
    double rateLoadingByRoute(const NordicLiabilityLedgerInput& in) const;
    double rateBrokerageForPeril(const NordicLiabilityLedgerInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
