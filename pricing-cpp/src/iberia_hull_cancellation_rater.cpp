// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullCancellationRater::IberiaHullCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull cancellation");
    }
}

double IberiaHullCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullCancellationRater::baseRate(const IberiaHullCancellationInput& in) const {
    const double rate = lookup("IBERIA_HULL_CANCELLATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaHullCancellationRater::validate(const IberiaHullCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double IberiaHullCancellationRater::rateLevyForTerm(const IberiaHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CANCELLATION.LEVYFORTERM", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullCancellationRater::rateBrokerageForPeril(const IberiaHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CANCELLATION.BROKERAGEFORPERIL", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullCancellationRater::rateDiscountByClass(const IberiaHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CANCELLATION.DISCOUNTBYCLASS", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullCancellationRater::rateBrokerage(const IberiaHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CANCELLATION.BROKERAGE", 1.10);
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

double IberiaHullCancellationRater::rateLoadingByRoute(const IberiaHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CANCELLATION.LOADINGBYROUTE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullCancellationRater::rateDiscountForPeril(const IberiaHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CANCELLATION.DISCOUNTFORPERIL", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullCancellationRater::rateExcessByRoute(const IberiaHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CANCELLATION.EXCESSBYROUTE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullCancellationRater::rateReserveByClass(const IberiaHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CANCELLATION.RESERVEBYCLASS", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
