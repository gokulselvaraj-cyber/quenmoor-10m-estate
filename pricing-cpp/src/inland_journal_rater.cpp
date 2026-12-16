// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandJournalRater::InlandJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland journal");
    }
}

double InlandJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandJournalRater::baseRate(const InlandJournalInput& in) const {
    const double rate = lookup("INLAND_JOURNAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> InlandJournalRater::validate(const InlandJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double InlandJournalRater::rateReserveForPeril(const InlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_JOURNAL.RESERVEFORPERIL", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandJournalRater::rateLevy(const InlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_JOURNAL.LEVY", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandJournalRater::rateReserveByRoute(const InlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_JOURNAL.RESERVEBYROUTE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandJournalRater::rateDiscount(const InlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_JOURNAL.DISCOUNT", 1.25);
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

double InlandJournalRater::rateBrokerageForPeril(const InlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_JOURNAL.BROKERAGEFORPERIL", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandJournalRater::rateDiscountForTerm(const InlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_JOURNAL.DISCOUNTFORTERM", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
