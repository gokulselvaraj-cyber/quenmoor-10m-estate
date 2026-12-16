// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageJournalRater::ApacStorageJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage journal");
    }
}

double ApacStorageJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageJournalRater::baseRate(const ApacStorageJournalInput& in) const {
    const double rate = lookup("APAC_STORAGE_JOURNAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacStorageJournalRater::validate(const ApacStorageJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacStorageJournalRater::rateReserveByAge(const ApacStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_JOURNAL.RESERVEBYAGE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageJournalRater::rateReserveByClass(const ApacStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_JOURNAL.RESERVEBYCLASS", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageJournalRater::rateReserve(const ApacStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_JOURNAL.RESERVE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageJournalRater::rateExcessForPeril(const ApacStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_JOURNAL.EXCESSFORPERIL", 0.85);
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

double ApacStorageJournalRater::rateDiscountByRoute(const ApacStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_JOURNAL.DISCOUNTBYROUTE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageJournalRater::rateLevyByClass(const ApacStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_JOURNAL.LEVYBYCLASS", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
