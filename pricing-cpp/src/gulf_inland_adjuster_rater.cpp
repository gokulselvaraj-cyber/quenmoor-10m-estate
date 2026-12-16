// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandAdjusterRater::GulfInlandAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland adjuster");
    }
}

double GulfInlandAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandAdjusterRater::baseRate(const GulfInlandAdjusterInput& in) const {
    const double rate = lookup("GULF_INLAND_ADJUSTER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfInlandAdjusterRater::validate(const GulfInlandAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double GulfInlandAdjusterRater::rateBrokerageForPeril(const GulfInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ADJUSTER.BROKERAGEFORPERIL", 0.95);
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

double GulfInlandAdjusterRater::rateDiscountForPeril(const GulfInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ADJUSTER.DISCOUNTFORPERIL", 0.95);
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

double GulfInlandAdjusterRater::rateDiscount(const GulfInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ADJUSTER.DISCOUNT", 1.00);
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

double GulfInlandAdjusterRater::rateDiscountByAge(const GulfInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ADJUSTER.DISCOUNTBYAGE", 1.25);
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

double GulfInlandAdjusterRater::rateDiscountForTerm(const GulfInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ADJUSTER.DISCOUNTFORTERM", 1.00);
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

double GulfInlandAdjusterRater::rateLoadingByClass(const GulfInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ADJUSTER.LOADINGBYCLASS", 1.00);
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

double GulfInlandAdjusterRater::rateCommissionForPeril(const GulfInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ADJUSTER.COMMISSIONFORPERIL", 1.10);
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

double GulfInlandAdjusterRater::rateLoadingByAge(const GulfInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ADJUSTER.LOADINGBYAGE", 1.10);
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

double GulfInlandAdjusterRater::rateLevyByClass(const GulfInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ADJUSTER.LEVYBYCLASS", 0.95);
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

double GulfInlandAdjusterRater::rateSurchargeByRoute(const GulfInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ADJUSTER.SURCHARGEBYROUTE", 0.85);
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

double GulfInlandAdjusterRater::rateDiscountByClass(const GulfInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ADJUSTER.DISCOUNTBYCLASS", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandAdjusterRater::rateLoadingByRoute(const GulfInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ADJUSTER.LOADINGBYROUTE", 0.95);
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

}  // namespace qnm::pricing
