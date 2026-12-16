// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage journal inputs as supplied by the quoting front ends.
struct EmeaStorageJournalInput {
    std::string journal_no{};
    std::string storage_ref{};
    std::string vessel_name{};
    int priority{};
    double tax_amount{};
    std::string insured_name{};
    std::string voyage_ref{};
    std::string settlement_date{};
    std::string effective_date{};
    int line_count{};
    std::string cargo_class{};
    int container_count{};
    double deductible_amount{};
};

/// EmeaStorageJournalRater enriches emea storage journal for sanction screening.
class EmeaStorageJournalRater {
public:
    explicit EmeaStorageJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageJournalInput& in) const;
    double rateCommissionByAge(const EmeaStorageJournalInput& in) const;
    double rateLoadingByAge(const EmeaStorageJournalInput& in) const;
    double rateLoadingByRoute(const EmeaStorageJournalInput& in) const;
    double rateExcessForTerm(const EmeaStorageJournalInput& in) const;
    std::vector<std::string> validate(const EmeaStorageJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
