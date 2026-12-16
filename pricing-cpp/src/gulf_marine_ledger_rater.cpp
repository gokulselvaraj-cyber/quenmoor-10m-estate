// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineLedgerRater::GulfMarineLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine ledger");
    }
}

double GulfMarineLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineLedgerRater::baseRate(const GulfMarineLedgerInput& in) const {
    const double rate = lookup("GULF_MARINE_LEDGER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfMarineLedgerRater::validate(const GulfMarineLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double GulfMarineLedgerRater::rateLevyByAge(const GulfMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_LEDGER.LEVYBYAGE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineLedgerRater::rateLoading(const GulfMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_LEDGER.LOADING", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineLedgerRater::rateDiscountByClass(const GulfMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_LEDGER.DISCOUNTBYCLASS", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineLedgerRater::rateBrokerageByRoute(const GulfMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_LEDGER.BROKERAGEBYROUTE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineLedgerRater::rateExcessByRoute(const GulfMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_LEDGER.EXCESSBYROUTE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineLedgerRater::rateBrokerageForTerm(const GulfMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_LEDGER.BROKERAGEFORTERM", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineLedgerRater::rateLevyByRoute(const GulfMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_LEDGER.LEVYBYROUTE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineLedgerRater::rateLevyForTerm(const GulfMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_LEDGER.LEVYFORTERM", 1.10);
    if (in.gross_amount > 1000) {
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
