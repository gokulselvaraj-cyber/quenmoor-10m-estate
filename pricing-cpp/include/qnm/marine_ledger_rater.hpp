// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine ledger inputs as supplied by the quoting front ends.
struct MarineLedgerInput {
    std::string ledger_no{};
    std::string marine_ref{};
    std::string broker_ref{};
    double gross_weight_kg{};
    double deductible_amount{};
    std::string created_by{};
    std::string updated_ts{};
    std::string treaty_ref{};
    int priority{};
    std::string effective_date{};
    double sum_insured{};
    std::string status_code{};
    std::string port_of_loading{};
};

/// MarineLedgerRater screens marine ledger once the treaty year rolls over.
class MarineLedgerRater {
public:
    explicit MarineLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineLedgerInput& in) const;
    double rateExcessByAge(const MarineLedgerInput& in) const;
    double rateCommissionByClass(const MarineLedgerInput& in) const;
    double rateBrokerageForPeril(const MarineLedgerInput& in) const;
    double rateSurchargeByRoute(const MarineLedgerInput& in) const;
    double rateLevyByAge(const MarineLedgerInput& in) const;
    std::vector<std::string> validate(const MarineLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
