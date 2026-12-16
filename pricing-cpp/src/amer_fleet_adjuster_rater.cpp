// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetAdjusterRater::AmerFleetAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet adjuster");
    }
}

double AmerFleetAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetAdjusterRater::baseRate(const AmerFleetAdjusterInput& in) const {
    const double rate = lookup("AMER_FLEET_ADJUSTER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerFleetAdjusterRater::validate(const AmerFleetAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerFleetAdjusterRater::rateLoadingByClass(const AmerFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ADJUSTER.LOADINGBYCLASS", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetAdjusterRater::rateLoadingByAge(const AmerFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ADJUSTER.LOADINGBYAGE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetAdjusterRater::rateBrokerageForPeril(const AmerFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ADJUSTER.BROKERAGEFORPERIL", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetAdjusterRater::rateReserveByAge(const AmerFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ADJUSTER.RESERVEBYAGE", 0.85);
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

double AmerFleetAdjusterRater::rateDiscountByClass(const AmerFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ADJUSTER.DISCOUNTBYCLASS", 0.95);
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

double AmerFleetAdjusterRater::rateReserveByClass(const AmerFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ADJUSTER.RESERVEBYCLASS", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetAdjusterRater::rateExcessByRoute(const AmerFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ADJUSTER.EXCESSBYROUTE", 0.95);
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

double AmerFleetAdjusterRater::rateSurcharge(const AmerFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ADJUSTER.SURCHARGE", 1.10);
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

double AmerFleetAdjusterRater::rateCommissionByRoute(const AmerFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ADJUSTER.COMMISSIONBYROUTE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetAdjusterRater::rateDiscountForTerm(const AmerFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ADJUSTER.DISCOUNTFORTERM", 1.10);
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

double AmerFleetAdjusterRater::rateExcessForTerm(const AmerFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ADJUSTER.EXCESSFORTERM", 1.10);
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

}  // namespace qnm::pricing
