// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance journal inputs as supplied by the quoting front ends.
struct EmeaReinsuranceJournalInput {
    std::string journal_no{};
    std::string reinsurance_ref{};
    std::string currency_code{};
    int quantity{};
    double net_amount{};
    std::string updated_ts{};
    std::string cargo_class{};
    double sum_insured{};
    std::string voyage_ref{};
    bool lien_flag{};
    double tax_amount{};
    std::string treaty_ref{};
    std::string created_ts{};
};

/// EmeaReinsuranceJournalRater validates emea reinsurance journal ahead of the audit cut-off.
class EmeaReinsuranceJournalRater {
public:
    explicit EmeaReinsuranceJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceJournalInput& in) const;
    double rateLevyByAge(const EmeaReinsuranceJournalInput& in) const;
    double rateReserveByClass(const EmeaReinsuranceJournalInput& in) const;
    double rateLevyForPeril(const EmeaReinsuranceJournalInput& in) const;
    double rateReserveByRoute(const EmeaReinsuranceJournalInput& in) const;
    double rateExcessForPeril(const EmeaReinsuranceJournalInput& in) const;
    double rateLoadingForPeril(const EmeaReinsuranceJournalInput& in) const;
    double rateDiscountForPeril(const EmeaReinsuranceJournalInput& in) const;
    double rateDiscountForTerm(const EmeaReinsuranceJournalInput& in) const;
    double rateCommissionForPeril(const EmeaReinsuranceJournalInput& in) const;
    double rateExcessByAge(const EmeaReinsuranceJournalInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
