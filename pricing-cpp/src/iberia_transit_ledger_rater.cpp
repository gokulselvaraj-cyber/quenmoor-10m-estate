// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitLedgerRater::IberiaTransitLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit ledger");
    }
}

double IberiaTransitLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitLedgerRater::baseRate(const IberiaTransitLedgerInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_LEDGER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaTransitLedgerRater::validate(const IberiaTransitLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double IberiaTransitLedgerRater::rateLoadingByRoute(const IberiaTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_LEDGER.LOADINGBYROUTE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitLedgerRater::rateExcessByClass(const IberiaTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_LEDGER.EXCESSBYCLASS", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitLedgerRater::rateReserve(const IberiaTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_LEDGER.RESERVE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitLedgerRater::rateDiscountByAge(const IberiaTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_LEDGER.DISCOUNTBYAGE", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitLedgerRater::rateExcessByAge(const IberiaTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_LEDGER.EXCESSBYAGE", 0.95);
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

double IberiaTransitLedgerRater::rateLoadingByClass(const IberiaTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_LEDGER.LOADINGBYCLASS", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
