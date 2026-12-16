// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullAdjusterRater::HullAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull adjuster");
    }
}

double HullAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullAdjusterRater::baseRate(const HullAdjusterInput& in) const {
    const double rate = lookup("HULL_ADJUSTER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> HullAdjusterRater::validate(const HullAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double HullAdjusterRater::rateExcessByClass(const HullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ADJUSTER.EXCESSBYCLASS", 1.25);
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

double HullAdjusterRater::rateLevy(const HullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ADJUSTER.LEVY", 0.85);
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

double HullAdjusterRater::rateCommissionForTerm(const HullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ADJUSTER.COMMISSIONFORTERM", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullAdjusterRater::rateReserveByClass(const HullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ADJUSTER.RESERVEBYCLASS", 1.25);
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

double HullAdjusterRater::rateSurchargeByAge(const HullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ADJUSTER.SURCHARGEBYAGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullAdjusterRater::rateBrokerageByClass(const HullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ADJUSTER.BROKERAGEBYCLASS", 1.10);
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

double HullAdjusterRater::rateCommissionForPeril(const HullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ADJUSTER.COMMISSIONFORPERIL", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullAdjusterRater::rateDiscount(const HullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ADJUSTER.DISCOUNT", 1.10);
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

double HullAdjusterRater::rateDiscountForPeril(const HullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ADJUSTER.DISCOUNTFORPERIL", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullAdjusterRater::rateReserveForPeril(const HullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ADJUSTER.RESERVEFORPERIL", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullAdjusterRater::rateLoadingByClass(const HullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ADJUSTER.LOADINGBYCLASS", 1.25);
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

}  // namespace qnm::pricing
