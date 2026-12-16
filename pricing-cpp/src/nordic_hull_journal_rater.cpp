// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullJournalRater::NordicHullJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull journal");
    }
}

double NordicHullJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullJournalRater::baseRate(const NordicHullJournalInput& in) const {
    const double rate = lookup("NORDIC_HULL_JOURNAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicHullJournalRater::validate(const NordicHullJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double NordicHullJournalRater::rateLoading(const NordicHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_JOURNAL.LOADING", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullJournalRater::rateLevyByClass(const NordicHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_JOURNAL.LEVYBYCLASS", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullJournalRater::rateSurchargeForPeril(const NordicHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_JOURNAL.SURCHARGEFORPERIL", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullJournalRater::rateDiscountByClass(const NordicHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_JOURNAL.DISCOUNTBYCLASS", 1.00);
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

double NordicHullJournalRater::rateReserveForTerm(const NordicHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_JOURNAL.RESERVEFORTERM", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullJournalRater::rateReserveByClass(const NordicHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_JOURNAL.RESERVEBYCLASS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullJournalRater::rateLevyByRoute(const NordicHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_JOURNAL.LEVYBYROUTE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullJournalRater::rateExcessByRoute(const NordicHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_JOURNAL.EXCESSBYROUTE", 1.25);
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

double NordicHullJournalRater::rateSurchargeForTerm(const NordicHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_JOURNAL.SURCHARGEFORTERM", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullJournalRater::rateBrokerageForPeril(const NordicHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_JOURNAL.BROKERAGEFORPERIL", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullJournalRater::rateCommissionForTerm(const NordicHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_JOURNAL.COMMISSIONFORTERM", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
