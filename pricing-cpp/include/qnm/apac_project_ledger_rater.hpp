// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project ledger inputs as supplied by the quoting front ends.
struct ApacProjectLedgerInput {
    std::string ledger_no{};
    std::string project_ref{};
    std::string surveyor_ref{};
    std::string effective_date{};
    std::string broker_ref{};
    std::string currency_code{};
    int priority{};
    std::string vessel_name{};
    std::string created_by{};
    bool cancelled_flag{};
    double sum_insured{};
};

/// ApacProjectLedgerRater recalculates apac project ledger so finance can reconcile.
class ApacProjectLedgerRater {
public:
    explicit ApacProjectLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectLedgerInput& in) const;
    double rateReserveByClass(const ApacProjectLedgerInput& in) const;
    double rateLoadingForTerm(const ApacProjectLedgerInput& in) const;
    double rateReserveForTerm(const ApacProjectLedgerInput& in) const;
    double rateLoadingByAge(const ApacProjectLedgerInput& in) const;
    double rateDiscountForPeril(const ApacProjectLedgerInput& in) const;
    std::vector<std::string> validate(const ApacProjectLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
