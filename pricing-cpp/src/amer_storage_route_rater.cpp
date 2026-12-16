// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageRouteRater::AmerStorageRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage route");
    }
}

double AmerStorageRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageRouteRater::baseRate(const AmerStorageRouteInput& in) const {
    const double rate = lookup("AMER_STORAGE_ROUTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerStorageRouteRater::validate(const AmerStorageRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double AmerStorageRouteRater::rateCommissionByAge(const AmerStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ROUTE.COMMISSIONBYAGE", 0.95);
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

double AmerStorageRouteRater::rateLevy(const AmerStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ROUTE.LEVY", 0.85);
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

double AmerStorageRouteRater::rateLoadingForTerm(const AmerStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ROUTE.LOADINGFORTERM", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageRouteRater::rateReserveForTerm(const AmerStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ROUTE.RESERVEFORTERM", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageRouteRater::rateCommissionByClass(const AmerStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ROUTE.COMMISSIONBYCLASS", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageRouteRater::rateSurchargeByAge(const AmerStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ROUTE.SURCHARGEBYAGE", 1.00);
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

double AmerStorageRouteRater::rateCommissionForPeril(const AmerStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ROUTE.COMMISSIONFORPERIL", 0.95);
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

double AmerStorageRouteRater::rateLoadingForPeril(const AmerStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ROUTE.LOADINGFORPERIL", 1.00);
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

double AmerStorageRouteRater::rateLevyByAge(const AmerStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ROUTE.LEVYBYAGE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageRouteRater::rateSurchargeByRoute(const AmerStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ROUTE.SURCHARGEBYROUTE", 1.10);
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

double AmerStorageRouteRater::rateExcessForTerm(const AmerStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ROUTE.EXCESSFORTERM", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageRouteRater::rateLevyByRoute(const AmerStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ROUTE.LEVYBYROUTE", 1.00);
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

double AmerStorageRouteRater::rateLoadingByAge(const AmerStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ROUTE.LOADINGBYAGE", 0.95);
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

double AmerStorageRouteRater::rateDiscountByAge(const AmerStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ROUTE.DISCOUNTBYAGE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
