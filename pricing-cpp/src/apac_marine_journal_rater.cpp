// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineJournalRater::ApacMarineJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine journal");
    }
}

double ApacMarineJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineJournalRater::baseRate(const ApacMarineJournalInput& in) const {
    const double rate = lookup("APAC_MARINE_JOURNAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacMarineJournalRater::validate(const ApacMarineJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ApacMarineJournalRater::rateBrokerageForTerm(const ApacMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_JOURNAL.BROKERAGEFORTERM", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineJournalRater::rateDiscount(const ApacMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_JOURNAL.DISCOUNT", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineJournalRater::rateBrokerageByRoute(const ApacMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_JOURNAL.BROKERAGEBYROUTE", 0.85);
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

double ApacMarineJournalRater::rateLevyByRoute(const ApacMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_JOURNAL.LEVYBYROUTE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineJournalRater::rateLevyForPeril(const ApacMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_JOURNAL.LEVYFORPERIL", 1.00);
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

double ApacMarineJournalRater::rateLoadingForTerm(const ApacMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_JOURNAL.LOADINGFORTERM", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineJournalRater::rateExcess(const ApacMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_JOURNAL.EXCESS", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
