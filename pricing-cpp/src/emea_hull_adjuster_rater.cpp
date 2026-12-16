// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullAdjusterRater::EmeaHullAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull adjuster");
    }
}

double EmeaHullAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullAdjusterRater::baseRate(const EmeaHullAdjusterInput& in) const {
    const double rate = lookup("EMEA_HULL_ADJUSTER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaHullAdjusterRater::validate(const EmeaHullAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaHullAdjusterRater::rateExcessByClass(const EmeaHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ADJUSTER.EXCESSBYCLASS", 1.00);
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

double EmeaHullAdjusterRater::rateBrokerageForTerm(const EmeaHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ADJUSTER.BROKERAGEFORTERM", 1.10);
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

double EmeaHullAdjusterRater::rateLoadingByRoute(const EmeaHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ADJUSTER.LOADINGBYROUTE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullAdjusterRater::rateReserveByClass(const EmeaHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ADJUSTER.RESERVEBYCLASS", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullAdjusterRater::rateCommissionForTerm(const EmeaHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ADJUSTER.COMMISSIONFORTERM", 0.85);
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

double EmeaHullAdjusterRater::rateReserveForPeril(const EmeaHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ADJUSTER.RESERVEFORPERIL", 1.00);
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

double EmeaHullAdjusterRater::rateDiscountByAge(const EmeaHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ADJUSTER.DISCOUNTBYAGE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullAdjusterRater::rateDiscountByClass(const EmeaHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ADJUSTER.DISCOUNTBYCLASS", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullAdjusterRater::rateBrokerageForPeril(const EmeaHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ADJUSTER.BROKERAGEFORPERIL", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullAdjusterRater::rateLoadingByClass(const EmeaHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ADJUSTER.LOADINGBYCLASS", 0.95);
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

double EmeaHullAdjusterRater::rateLevyByAge(const EmeaHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ADJUSTER.LEVYBYAGE", 0.95);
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

double EmeaHullAdjusterRater::rateReserveByRoute(const EmeaHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ADJUSTER.RESERVEBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
