// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project journal inputs as supplied by the quoting front ends.
struct EmeaProjectJournalInput {
    std::string journal_no{};
    std::string project_ref{};
    std::string cargo_class{};
    int priority{};
    std::string country_code{};
    double rate_pct{};
    std::string created_by{};
    bool lien_flag{};
    std::string currency_code{};
    double deductible_amount{};
};

/// EmeaProjectJournalRater extracts emea project journal for the monthly bordereau.
class EmeaProjectJournalRater {
public:
    explicit EmeaProjectJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectJournalInput& in) const;
    double rateCommissionByAge(const EmeaProjectJournalInput& in) const;
    double rateLoadingForTerm(const EmeaProjectJournalInput& in) const;
    double rateLevyForTerm(const EmeaProjectJournalInput& in) const;
    double rateCommissionByRoute(const EmeaProjectJournalInput& in) const;
    std::vector<std::string> validate(const EmeaProjectJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
