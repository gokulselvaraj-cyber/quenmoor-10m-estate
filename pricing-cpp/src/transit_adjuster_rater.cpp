// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitAdjusterRater::TransitAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit adjuster");
    }
}

double TransitAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitAdjusterRater::baseRate(const TransitAdjusterInput& in) const {
    const double rate = lookup("TRANSIT_ADJUSTER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> TransitAdjusterRater::validate(const TransitAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double TransitAdjusterRater::rateSurchargeForPeril(const TransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ADJUSTER.SURCHARGEFORPERIL", 0.85);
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

double TransitAdjusterRater::rateExcessForPeril(const TransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ADJUSTER.EXCESSFORPERIL", 0.95);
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

double TransitAdjusterRater::rateLoadingForTerm(const TransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ADJUSTER.LOADINGFORTERM", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitAdjusterRater::rateLoadingByRoute(const TransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ADJUSTER.LOADINGBYROUTE", 1.10);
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

double TransitAdjusterRater::rateDiscountForPeril(const TransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ADJUSTER.DISCOUNTFORPERIL", 1.25);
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

double TransitAdjusterRater::rateDiscountByRoute(const TransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ADJUSTER.DISCOUNTBYROUTE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitAdjusterRater::rateCommissionByAge(const TransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ADJUSTER.COMMISSIONBYAGE", 1.00);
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

double TransitAdjusterRater::rateCommissionByClass(const TransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ADJUSTER.COMMISSIONBYCLASS", 0.95);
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

double TransitAdjusterRater::rateSurchargeByClass(const TransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ADJUSTER.SURCHARGEBYCLASS", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
