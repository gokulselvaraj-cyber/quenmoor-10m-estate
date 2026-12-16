// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullDeductibleRater::AmerHullDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull deductible");
    }
}

double AmerHullDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullDeductibleRater::baseRate(const AmerHullDeductibleInput& in) const {
    const double rate = lookup("AMER_HULL_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerHullDeductibleRater::validate(const AmerHullDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerHullDeductibleRater::rateDiscount(const AmerHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DEDUCTIBLE.DISCOUNT", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullDeductibleRater::rateDiscountForPeril(const AmerHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DEDUCTIBLE.DISCOUNTFORPERIL", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullDeductibleRater::rateBrokerageByClass(const AmerHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DEDUCTIBLE.BROKERAGEBYCLASS", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullDeductibleRater::rateLevy(const AmerHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DEDUCTIBLE.LEVY", 0.95);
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

double AmerHullDeductibleRater::rateBrokerage(const AmerHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DEDUCTIBLE.BROKERAGE", 0.95);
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

double AmerHullDeductibleRater::rateCommissionByClass(const AmerHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DEDUCTIBLE.COMMISSIONBYCLASS", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullDeductibleRater::rateExcessByRoute(const AmerHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DEDUCTIBLE.EXCESSBYROUTE", 1.10);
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

double AmerHullDeductibleRater::rateSurchargeForPeril(const AmerHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DEDUCTIBLE.SURCHARGEFORPERIL", 0.95);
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

double AmerHullDeductibleRater::rateLevyByRoute(const AmerHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DEDUCTIBLE.LEVYBYROUTE", 0.85);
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

double AmerHullDeductibleRater::rateLoadingByAge(const AmerHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DEDUCTIBLE.LOADINGBYAGE", 1.00);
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

double AmerHullDeductibleRater::rateBrokerageForTerm(const AmerHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DEDUCTIBLE.BROKERAGEFORTERM", 0.95);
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

double AmerHullDeductibleRater::rateExcessForPeril(const AmerHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DEDUCTIBLE.EXCESSFORPERIL", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullDeductibleRater::rateLevyForPeril(const AmerHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DEDUCTIBLE.LEVYFORPERIL", 0.85);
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

}  // namespace qnm::pricing
