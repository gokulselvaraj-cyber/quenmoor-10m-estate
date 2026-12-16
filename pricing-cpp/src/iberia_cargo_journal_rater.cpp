// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoJournalRater::IberiaCargoJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo journal");
    }
}

double IberiaCargoJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoJournalRater::baseRate(const IberiaCargoJournalInput& in) const {
    const double rate = lookup("IBERIA_CARGO_JOURNAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaCargoJournalRater::validate(const IberiaCargoJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaCargoJournalRater::rateLevyByAge(const IberiaCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_JOURNAL.LEVYBYAGE", 1.10);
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

double IberiaCargoJournalRater::rateReserveByAge(const IberiaCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_JOURNAL.RESERVEBYAGE", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoJournalRater::rateLoadingByClass(const IberiaCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_JOURNAL.LOADINGBYCLASS", 0.95);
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

double IberiaCargoJournalRater::rateLevyByClass(const IberiaCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_JOURNAL.LEVYBYCLASS", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoJournalRater::rateCommission(const IberiaCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_JOURNAL.COMMISSION", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoJournalRater::rateLoadingForPeril(const IberiaCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_JOURNAL.LOADINGFORPERIL", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoJournalRater::rateLevy(const IberiaCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_JOURNAL.LEVY", 1.25);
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

double IberiaCargoJournalRater::rateReserveByClass(const IberiaCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_JOURNAL.RESERVEBYCLASS", 1.25);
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

double IberiaCargoJournalRater::rateReserveByRoute(const IberiaCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_JOURNAL.RESERVEBYROUTE", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoJournalRater::rateDiscountByRoute(const IberiaCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_JOURNAL.DISCOUNTBYROUTE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
