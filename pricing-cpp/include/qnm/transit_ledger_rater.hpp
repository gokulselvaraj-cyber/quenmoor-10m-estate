// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit ledger inputs as supplied by the quoting front ends.
struct TransitLedgerInput {
    std::string ledger_no{};
    std::string transit_ref{};
    std::string broker_ref{};
    std::string remarks{};
    std::string port_of_discharge{};
    double sum_insured{};
    std::string created_by{};
    int priority{};
    std::string effective_date{};
    double deductible_amount{};
    int container_count{};
};

/// TransitLedgerRater validates transit ledger for sanction screening.
class TransitLedgerRater {
public:
    explicit TransitLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitLedgerInput& in) const;
    double rateDiscountForPeril(const TransitLedgerInput& in) const;
    double rateBrokerageByRoute(const TransitLedgerInput& in) const;
    double rateLevyByAge(const TransitLedgerInput& in) const;
    double rateLevyForTerm(const TransitLedgerInput& in) const;
    double rateSurchargeByRoute(const TransitLedgerInput& in) const;
    double rateCommission(const TransitLedgerInput& in) const;
    std::vector<std::string> validate(const TransitLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
