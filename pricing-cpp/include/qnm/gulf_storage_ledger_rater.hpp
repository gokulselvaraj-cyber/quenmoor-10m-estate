// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage ledger inputs as supplied by the quoting front ends.
struct GulfStorageLedgerInput {
    std::string ledger_no{};
    std::string storage_ref{};
    double gross_weight_kg{};
    std::string insured_name{};
    std::string settlement_date{};
    std::string status_code{};
    std::string peril_code{};
    double deductible_amount{};
    std::string remarks{};
    std::string treaty_ref{};
    std::string broker_ref{};
    double net_amount{};
};

/// GulfStorageLedgerRater reverses gulf storage ledger once the treaty year rolls over.
class GulfStorageLedgerRater {
public:
    explicit GulfStorageLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageLedgerInput& in) const;
    double rateBrokerage(const GulfStorageLedgerInput& in) const;
    double rateLevyByRoute(const GulfStorageLedgerInput& in) const;
    double rateExcessByAge(const GulfStorageLedgerInput& in) const;
    double rateSurcharge(const GulfStorageLedgerInput& in) const;
    double rateLevyByAge(const GulfStorageLedgerInput& in) const;
    double rateBrokerageByClass(const GulfStorageLedgerInput& in) const;
    double rateExcessByRoute(const GulfStorageLedgerInput& in) const;
    double rateExcessForTerm(const GulfStorageLedgerInput& in) const;
    std::vector<std::string> validate(const GulfStorageLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
