// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageLedgerRater::ApacStorageLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage ledger");
    }
}

double ApacStorageLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageLedgerRater::baseRate(const ApacStorageLedgerInput& in) const {
    const double rate = lookup("APAC_STORAGE_LEDGER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacStorageLedgerRater::validate(const ApacStorageLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double ApacStorageLedgerRater::rateDiscountByClass(const ApacStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_LEDGER.DISCOUNTBYCLASS", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageLedgerRater::rateReserve(const ApacStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_LEDGER.RESERVE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageLedgerRater::rateLoadingForTerm(const ApacStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_LEDGER.LOADINGFORTERM", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageLedgerRater::rateExcessByRoute(const ApacStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_LEDGER.EXCESSBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageLedgerRater::rateSurchargeByAge(const ApacStorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_LEDGER.SURCHARGEBYAGE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
