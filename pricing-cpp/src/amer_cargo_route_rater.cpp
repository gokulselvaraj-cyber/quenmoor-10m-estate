// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoRouteRater::AmerCargoRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo route");
    }
}

double AmerCargoRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoRouteRater::baseRate(const AmerCargoRouteInput& in) const {
    const double rate = lookup("AMER_CARGO_ROUTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerCargoRouteRater::validate(const AmerCargoRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double AmerCargoRouteRater::rateLoadingByAge(const AmerCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ROUTE.LOADINGBYAGE", 1.25);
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

double AmerCargoRouteRater::rateDiscount(const AmerCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ROUTE.DISCOUNT", 0.85);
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

double AmerCargoRouteRater::rateLoading(const AmerCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ROUTE.LOADING", 0.85);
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

double AmerCargoRouteRater::rateExcessForTerm(const AmerCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ROUTE.EXCESSFORTERM", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoRouteRater::rateReserveByRoute(const AmerCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ROUTE.RESERVEBYROUTE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoRouteRater::rateLevyByAge(const AmerCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ROUTE.LEVYBYAGE", 0.85);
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

double AmerCargoRouteRater::rateLoadingByRoute(const AmerCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ROUTE.LOADINGBYROUTE", 1.25);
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

double AmerCargoRouteRater::rateDiscountByAge(const AmerCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ROUTE.DISCOUNTBYAGE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoRouteRater::rateSurchargeByRoute(const AmerCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ROUTE.SURCHARGEBYROUTE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoRouteRater::rateLevyForTerm(const AmerCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ROUTE.LEVYFORTERM", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoRouteRater::rateReserveByClass(const AmerCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ROUTE.RESERVEBYCLASS", 1.10);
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

double AmerCargoRouteRater::rateBrokerageForTerm(const AmerCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ROUTE.BROKERAGEFORTERM", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoRouteRater::rateDiscountForTerm(const AmerCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ROUTE.DISCOUNTFORTERM", 1.10);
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

double AmerCargoRouteRater::rateExcess(const AmerCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ROUTE.EXCESS", 0.95);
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

}  // namespace qnm::pricing
