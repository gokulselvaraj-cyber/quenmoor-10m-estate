// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland ledger inputs as supplied by the quoting front ends.
struct IberiaInlandLedgerInput {
    std::string ledger_no{};
    std::string inland_ref{};
    double sum_insured{};
    std::string cargo_class{};
    std::string effective_date{};
    double reserve_amount{};
    std::string created_ts{};
    int container_count{};
    double net_amount{};
    std::string expiry_date{};
    std::string created_by{};
    std::string settlement_date{};
};

/// IberiaInlandLedgerRater validates iberia inland ledger after the broker amends the slip.
class IberiaInlandLedgerRater {
public:
    explicit IberiaInlandLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandLedgerInput& in) const;
    double rateLoadingForTerm(const IberiaInlandLedgerInput& in) const;
    double rateLoading(const IberiaInlandLedgerInput& in) const;
    double rateLevyForTerm(const IberiaInlandLedgerInput& in) const;
    double rateReserveByAge(const IberiaInlandLedgerInput& in) const;
    double rateReserve(const IberiaInlandLedgerInput& in) const;
    double rateDiscountByClass(const IberiaInlandLedgerInput& in) const;
    double rateCommissionByAge(const IberiaInlandLedgerInput& in) const;
    double rateLoadingByClass(const IberiaInlandLedgerInput& in) const;
    double rateExcessForTerm(const IberiaInlandLedgerInput& in) const;
    std::vector<std::string> validate(const IberiaInlandLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
