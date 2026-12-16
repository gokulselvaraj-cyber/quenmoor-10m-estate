// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullWarrantyRater::IberiaHullWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull warranty");
    }
}

double IberiaHullWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullWarrantyRater::baseRate(const IberiaHullWarrantyInput& in) const {
    const double rate = lookup("IBERIA_HULL_WARRANTY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaHullWarrantyRater::validate(const IberiaHullWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double IberiaHullWarrantyRater::rateDiscountByAge(const IberiaHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_WARRANTY.DISCOUNTBYAGE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullWarrantyRater::rateSurchargeByRoute(const IberiaHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_WARRANTY.SURCHARGEBYROUTE", 1.00);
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

double IberiaHullWarrantyRater::rateLoadingByRoute(const IberiaHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_WARRANTY.LOADINGBYROUTE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullWarrantyRater::rateBrokerageByRoute(const IberiaHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_WARRANTY.BROKERAGEBYROUTE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullWarrantyRater::rateBrokerageByClass(const IberiaHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_WARRANTY.BROKERAGEBYCLASS", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullWarrantyRater::rateExcessByRoute(const IberiaHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_WARRANTY.EXCESSBYROUTE", 1.25);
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

double IberiaHullWarrantyRater::rateReserveForPeril(const IberiaHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_WARRANTY.RESERVEFORPERIL", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullWarrantyRater::rateSurchargeForPeril(const IberiaHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_WARRANTY.SURCHARGEFORPERIL", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullWarrantyRater::rateReserveByRoute(const IberiaHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_WARRANTY.RESERVEBYROUTE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullWarrantyRater::rateLevyByAge(const IberiaHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_WARRANTY.LEVYBYAGE", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
