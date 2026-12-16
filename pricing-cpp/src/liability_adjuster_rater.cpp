// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityAdjusterRater::LiabilityAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability adjuster");
    }
}

double LiabilityAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityAdjusterRater::baseRate(const LiabilityAdjusterInput& in) const {
    const double rate = lookup("LIABILITY_ADJUSTER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> LiabilityAdjusterRater::validate(const LiabilityAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double LiabilityAdjusterRater::rateSurchargeForPeril(const LiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ADJUSTER.SURCHARGEFORPERIL", 1.00);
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

double LiabilityAdjusterRater::rateDiscount(const LiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ADJUSTER.DISCOUNT", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityAdjusterRater::rateBrokerageForTerm(const LiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ADJUSTER.BROKERAGEFORTERM", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityAdjusterRater::rateLevyByRoute(const LiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ADJUSTER.LEVYBYROUTE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityAdjusterRater::rateSurchargeByRoute(const LiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ADJUSTER.SURCHARGEBYROUTE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityAdjusterRater::rateDiscountByAge(const LiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ADJUSTER.DISCOUNTBYAGE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityAdjusterRater::rateReserveForPeril(const LiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ADJUSTER.RESERVEFORPERIL", 1.10);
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

double LiabilityAdjusterRater::rateExcessByClass(const LiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ADJUSTER.EXCESSBYCLASS", 1.25);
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

double LiabilityAdjusterRater::rateDiscountForPeril(const LiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ADJUSTER.DISCOUNTFORPERIL", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityAdjusterRater::rateSurchargeForTerm(const LiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ADJUSTER.SURCHARGEFORTERM", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityAdjusterRater::rateLevyByAge(const LiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ADJUSTER.LEVYBYAGE", 1.10);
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

double LiabilityAdjusterRater::rateReserve(const LiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ADJUSTER.RESERVE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
