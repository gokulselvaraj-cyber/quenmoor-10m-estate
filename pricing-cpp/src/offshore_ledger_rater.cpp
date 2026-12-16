// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreLedgerRater::OffshoreLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore ledger");
    }
}

double OffshoreLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreLedgerRater::baseRate(const OffshoreLedgerInput& in) const {
    const double rate = lookup("OFFSHORE_LEDGER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> OffshoreLedgerRater::validate(const OffshoreLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double OffshoreLedgerRater::rateSurchargeForTerm(const OffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LEDGER.SURCHARGEFORTERM", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreLedgerRater::rateLoadingByClass(const OffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LEDGER.LOADINGBYCLASS", 1.00);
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

double OffshoreLedgerRater::rateLoadingByRoute(const OffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LEDGER.LOADINGBYROUTE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreLedgerRater::rateExcessByAge(const OffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LEDGER.EXCESSBYAGE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreLedgerRater::rateBrokerageForTerm(const OffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LEDGER.BROKERAGEFORTERM", 1.25);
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

}  // namespace qnm::pricing
