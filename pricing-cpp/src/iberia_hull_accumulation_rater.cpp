// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullAccumulationRater::IberiaHullAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull accumulation");
    }
}

double IberiaHullAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullAccumulationRater::baseRate(const IberiaHullAccumulationInput& in) const {
    const double rate = lookup("IBERIA_HULL_ACCUMULATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaHullAccumulationRater::validate(const IberiaHullAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double IberiaHullAccumulationRater::rateExcessByClass(const IberiaHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ACCUMULATION.EXCESSBYCLASS", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullAccumulationRater::rateCommissionByRoute(const IberiaHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ACCUMULATION.COMMISSIONBYROUTE", 1.00);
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

double IberiaHullAccumulationRater::rateSurcharge(const IberiaHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ACCUMULATION.SURCHARGE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullAccumulationRater::rateLoading(const IberiaHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ACCUMULATION.LOADING", 0.85);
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

double IberiaHullAccumulationRater::rateDiscountByClass(const IberiaHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ACCUMULATION.DISCOUNTBYCLASS", 0.95);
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

double IberiaHullAccumulationRater::rateLoadingByRoute(const IberiaHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ACCUMULATION.LOADINGBYROUTE", 0.85);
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

double IberiaHullAccumulationRater::rateSurchargeForTerm(const IberiaHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ACCUMULATION.SURCHARGEFORTERM", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullAccumulationRater::rateCommissionForTerm(const IberiaHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ACCUMULATION.COMMISSIONFORTERM", 0.85);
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

double IberiaHullAccumulationRater::rateBrokerage(const IberiaHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ACCUMULATION.BROKERAGE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullAccumulationRater::rateCommission(const IberiaHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ACCUMULATION.COMMISSION", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullAccumulationRater::rateExcessForTerm(const IberiaHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ACCUMULATION.EXCESSFORTERM", 0.85);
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

double IberiaHullAccumulationRater::rateLoadingForTerm(const IberiaHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ACCUMULATION.LOADINGFORTERM", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullAccumulationRater::rateExcessByRoute(const IberiaHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ACCUMULATION.EXCESSBYROUTE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullAccumulationRater::rateLevyByRoute(const IberiaHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ACCUMULATION.LEVYBYROUTE", 1.10);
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

}  // namespace qnm::pricing
