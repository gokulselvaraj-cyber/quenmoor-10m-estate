// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectJournalRater::EmeaProjectJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project journal");
    }
}

double EmeaProjectJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectJournalRater::baseRate(const EmeaProjectJournalInput& in) const {
    const double rate = lookup("EMEA_PROJECT_JOURNAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaProjectJournalRater::validate(const EmeaProjectJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double EmeaProjectJournalRater::rateCommissionByAge(const EmeaProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_JOURNAL.COMMISSIONBYAGE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectJournalRater::rateLoadingForTerm(const EmeaProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_JOURNAL.LOADINGFORTERM", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectJournalRater::rateLevyForTerm(const EmeaProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_JOURNAL.LEVYFORTERM", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectJournalRater::rateCommissionByRoute(const EmeaProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_JOURNAL.COMMISSIONBYROUTE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
