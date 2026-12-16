// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullAdjusterRater::NordicHullAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull adjuster");
    }
}

double NordicHullAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullAdjusterRater::baseRate(const NordicHullAdjusterInput& in) const {
    const double rate = lookup("NORDIC_HULL_ADJUSTER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicHullAdjusterRater::validate(const NordicHullAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double NordicHullAdjusterRater::rateBrokerageForTerm(const NordicHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ADJUSTER.BROKERAGEFORTERM", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullAdjusterRater::rateReserveByAge(const NordicHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ADJUSTER.RESERVEBYAGE", 0.85);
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

double NordicHullAdjusterRater::rateLevy(const NordicHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ADJUSTER.LEVY", 1.25);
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

double NordicHullAdjusterRater::rateLevyByAge(const NordicHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ADJUSTER.LEVYBYAGE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullAdjusterRater::rateSurchargeForPeril(const NordicHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ADJUSTER.SURCHARGEFORPERIL", 1.25);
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

double NordicHullAdjusterRater::rateBrokerageByRoute(const NordicHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ADJUSTER.BROKERAGEBYROUTE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullAdjusterRater::rateLoadingByAge(const NordicHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ADJUSTER.LOADINGBYAGE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullAdjusterRater::rateSurchargeByClass(const NordicHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ADJUSTER.SURCHARGEBYCLASS", 1.00);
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

double NordicHullAdjusterRater::rateExcessByRoute(const NordicHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ADJUSTER.EXCESSBYROUTE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullAdjusterRater::rateSurchargeForTerm(const NordicHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ADJUSTER.SURCHARGEFORTERM", 1.25);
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

double NordicHullAdjusterRater::rateSurchargeByAge(const NordicHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ADJUSTER.SURCHARGEBYAGE", 1.10);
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

}  // namespace qnm::pricing
