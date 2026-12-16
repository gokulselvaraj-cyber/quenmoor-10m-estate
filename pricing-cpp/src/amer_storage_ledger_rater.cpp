// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageLedgerRater::AmerStorageLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage ledger");
    }
}

double AmerStorageLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageLedgerRater::baseRate(const AmerStorageLedgerInput& in) const {
    const double rate = lookup("AMER_STORAGE_LEDGER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerStorageLedgerRater::validate(const AmerStorageLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double AmerStorageLedgerRater::rateLoading(const AmerStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_LEDGER.LOADING", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageLedgerRater::rateLoadingForTerm(const AmerStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_LEDGER.LOADINGFORTERM", 1.25);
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

double AmerStorageLedgerRater::rateLevyByAge(const AmerStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_LEDGER.LEVYBYAGE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageLedgerRater::rateExcess(const AmerStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_LEDGER.EXCESS", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageLedgerRater::rateLevyByClass(const AmerStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_LEDGER.LEVYBYCLASS", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
