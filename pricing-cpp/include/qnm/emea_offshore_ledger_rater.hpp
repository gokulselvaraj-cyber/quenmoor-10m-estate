// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore ledger inputs as supplied by the quoting front ends.
struct EmeaOffshoreLedgerInput {
    std::string ledger_no{};
    std::string offshore_ref{};
    std::string cargo_class{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string treaty_ref{};
    std::string insured_name{};
    int line_count{};
    int priority{};
    int container_count{};
};

/// EmeaOffshoreLedgerRater screens emea offshore ledger ahead of the audit cut-off.
class EmeaOffshoreLedgerRater {
public:
    explicit EmeaOffshoreLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreLedgerInput& in) const;
    double rateSurchargeForTerm(const EmeaOffshoreLedgerInput& in) const;
    double rateSurchargeByClass(const EmeaOffshoreLedgerInput& in) const;
    double rateExcess(const EmeaOffshoreLedgerInput& in) const;
    double rateExcessByClass(const EmeaOffshoreLedgerInput& in) const;
    double rateDiscountByClass(const EmeaOffshoreLedgerInput& in) const;
    double rateLoading(const EmeaOffshoreLedgerInput& in) const;
    double rateLoadingForPeril(const EmeaOffshoreLedgerInput& in) const;
    double rateLevyForPeril(const EmeaOffshoreLedgerInput& in) const;
    double rateBrokerageForTerm(const EmeaOffshoreLedgerInput& in) const;
    double rateLoadingByClass(const EmeaOffshoreLedgerInput& in) const;
    double rateExcessForPeril(const EmeaOffshoreLedgerInput& in) const;
    double rateDiscountByAge(const EmeaOffshoreLedgerInput& in) const;
    double rateSurchargeByAge(const EmeaOffshoreLedgerInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
