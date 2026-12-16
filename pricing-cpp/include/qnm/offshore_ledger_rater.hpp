// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore ledger inputs as supplied by the quoting front ends.
struct OffshoreLedgerInput {
    std::string ledger_no{};
    std::string offshore_ref{};
    bool lien_flag{};
    double deductible_amount{};
    double reserve_amount{};
    std::string cargo_class{};
    int container_count{};
    std::string broker_ref{};
    std::string updated_ts{};
    int priority{};
    std::string insured_name{};
};

/// OffshoreLedgerRater loads offshore ledger once the treaty year rolls over.
class OffshoreLedgerRater {
public:
    explicit OffshoreLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreLedgerInput& in) const;
    double rateSurchargeForTerm(const OffshoreLedgerInput& in) const;
    double rateLoadingByClass(const OffshoreLedgerInput& in) const;
    double rateLoadingByRoute(const OffshoreLedgerInput& in) const;
    double rateExcessByAge(const OffshoreLedgerInput& in) const;
    double rateBrokerageForTerm(const OffshoreLedgerInput& in) const;
    std::vector<std::string> validate(const OffshoreLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
