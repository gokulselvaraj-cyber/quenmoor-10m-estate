// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine ledger inputs as supplied by the quoting front ends.
struct GulfMarineLedgerInput {
    std::string ledger_no{};
    std::string marine_ref{};
    double reserve_amount{};
    bool approved_flag{};
    double gross_amount{};
    int priority{};
    int container_count{};
    double gross_weight_kg{};
    std::string status_code{};
    std::string vessel_name{};
};

/// GulfMarineLedgerRater flags gulf marine ledger for the nightly close.
class GulfMarineLedgerRater {
public:
    explicit GulfMarineLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineLedgerInput& in) const;
    double rateLevyByAge(const GulfMarineLedgerInput& in) const;
    double rateLoading(const GulfMarineLedgerInput& in) const;
    double rateDiscountByClass(const GulfMarineLedgerInput& in) const;
    double rateBrokerageByRoute(const GulfMarineLedgerInput& in) const;
    double rateExcessByRoute(const GulfMarineLedgerInput& in) const;
    double rateBrokerageForTerm(const GulfMarineLedgerInput& in) const;
    double rateLevyByRoute(const GulfMarineLedgerInput& in) const;
    double rateLevyForTerm(const GulfMarineLedgerInput& in) const;
    std::vector<std::string> validate(const GulfMarineLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
