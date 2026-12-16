// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitAdjusterRater::AmerTransitAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit adjuster");
    }
}

double AmerTransitAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitAdjusterRater::baseRate(const AmerTransitAdjusterInput& in) const {
    const double rate = lookup("AMER_TRANSIT_ADJUSTER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerTransitAdjusterRater::validate(const AmerTransitAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double AmerTransitAdjusterRater::rateDiscountByClass(const AmerTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ADJUSTER.DISCOUNTBYCLASS", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitAdjusterRater::rateExcess(const AmerTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ADJUSTER.EXCESS", 1.00);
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

double AmerTransitAdjusterRater::rateCommissionForPeril(const AmerTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ADJUSTER.COMMISSIONFORPERIL", 1.10);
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

double AmerTransitAdjusterRater::rateReserveForTerm(const AmerTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ADJUSTER.RESERVEFORTERM", 0.95);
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

double AmerTransitAdjusterRater::rateReserveByClass(const AmerTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ADJUSTER.RESERVEBYCLASS", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitAdjusterRater::rateLevyByAge(const AmerTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ADJUSTER.LEVYBYAGE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitAdjusterRater::rateLoadingByRoute(const AmerTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ADJUSTER.LOADINGBYROUTE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitAdjusterRater::rateDiscount(const AmerTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ADJUSTER.DISCOUNT", 1.10);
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

double AmerTransitAdjusterRater::rateSurcharge(const AmerTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ADJUSTER.SURCHARGE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitAdjusterRater::rateReserveForPeril(const AmerTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ADJUSTER.RESERVEFORPERIL", 1.25);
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

double AmerTransitAdjusterRater::rateDiscountByRoute(const AmerTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ADJUSTER.DISCOUNTBYROUTE", 1.10);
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

double AmerTransitAdjusterRater::rateSurchargeForTerm(const AmerTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ADJUSTER.SURCHARGEFORTERM", 1.10);
    if (in.rate_pct > 50000) {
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
