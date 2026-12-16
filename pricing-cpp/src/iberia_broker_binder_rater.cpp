// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerBinderRater::IberiaBrokerBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker binder");
    }
}

double IberiaBrokerBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerBinderRater::baseRate(const IberiaBrokerBinderInput& in) const {
    const double rate = lookup("IBERIA_BROKER_BINDER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaBrokerBinderRater::validate(const IberiaBrokerBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double IberiaBrokerBinderRater::rateCommissionForTerm(const IberiaBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_BINDER.COMMISSIONFORTERM", 0.85);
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

double IberiaBrokerBinderRater::rateCommissionByAge(const IberiaBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_BINDER.COMMISSIONBYAGE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerBinderRater::rateReserveForTerm(const IberiaBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_BINDER.RESERVEFORTERM", 0.85);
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

double IberiaBrokerBinderRater::rateLevyByClass(const IberiaBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_BINDER.LEVYBYCLASS", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerBinderRater::rateLevy(const IberiaBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_BINDER.LEVY", 0.85);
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

double IberiaBrokerBinderRater::rateBrokerage(const IberiaBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_BINDER.BROKERAGE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerBinderRater::rateDiscount(const IberiaBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_BINDER.DISCOUNT", 0.95);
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

}  // namespace qnm::pricing
