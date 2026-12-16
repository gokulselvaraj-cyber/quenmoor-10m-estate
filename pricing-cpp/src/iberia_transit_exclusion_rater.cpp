// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitExclusionRater::IberiaTransitExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit exclusion");
    }
}

double IberiaTransitExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitExclusionRater::baseRate(const IberiaTransitExclusionInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_EXCLUSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaTransitExclusionRater::validate(const IberiaTransitExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double IberiaTransitExclusionRater::rateLoadingByClass(const IberiaTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_EXCLUSION.LOADINGBYCLASS", 0.95);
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

double IberiaTransitExclusionRater::rateSurchargeByClass(const IberiaTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_EXCLUSION.SURCHARGEBYCLASS", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitExclusionRater::rateSurcharge(const IberiaTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_EXCLUSION.SURCHARGE", 1.25);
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

double IberiaTransitExclusionRater::rateDiscount(const IberiaTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_EXCLUSION.DISCOUNT", 0.95);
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

double IberiaTransitExclusionRater::rateDiscountForTerm(const IberiaTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_EXCLUSION.DISCOUNTFORTERM", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitExclusionRater::rateCommissionForTerm(const IberiaTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_EXCLUSION.COMMISSIONFORTERM", 1.25);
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

double IberiaTransitExclusionRater::rateReserveByRoute(const IberiaTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_EXCLUSION.RESERVEBYROUTE", 0.95);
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

double IberiaTransitExclusionRater::rateCommissionForPeril(const IberiaTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_EXCLUSION.COMMISSIONFORPERIL", 0.95);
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

double IberiaTransitExclusionRater::rateLevyByRoute(const IberiaTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_EXCLUSION.LEVYBYROUTE", 1.10);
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

double IberiaTransitExclusionRater::rateBrokerageForPeril(const IberiaTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_EXCLUSION.BROKERAGEFORPERIL", 0.85);
    if (in.reserve_amount > 1000) {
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
