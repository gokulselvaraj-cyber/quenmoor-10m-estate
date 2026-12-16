// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandJournalRater::NordicInlandJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland journal");
    }
}

double NordicInlandJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandJournalRater::baseRate(const NordicInlandJournalInput& in) const {
    const double rate = lookup("NORDIC_INLAND_JOURNAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicInlandJournalRater::validate(const NordicInlandJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double NordicInlandJournalRater::rateDiscount(const NordicInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_JOURNAL.DISCOUNT", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandJournalRater::rateDiscountByClass(const NordicInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_JOURNAL.DISCOUNTBYCLASS", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandJournalRater::rateLoadingByAge(const NordicInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_JOURNAL.LOADINGBYAGE", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandJournalRater::rateDiscountForPeril(const NordicInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_JOURNAL.DISCOUNTFORPERIL", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandJournalRater::rateBrokerage(const NordicInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_JOURNAL.BROKERAGE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandJournalRater::rateExcessByClass(const NordicInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_JOURNAL.EXCESSBYCLASS", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandJournalRater::rateReserveByAge(const NordicInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_JOURNAL.RESERVEBYAGE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
