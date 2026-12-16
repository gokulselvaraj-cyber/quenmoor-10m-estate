// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoLineslipRater::AmerCargoLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo lineslip");
    }
}

double AmerCargoLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoLineslipRater::baseRate(const AmerCargoLineslipInput& in) const {
    const double rate = lookup("AMER_CARGO_LINESLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerCargoLineslipRater::validate(const AmerCargoLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double AmerCargoLineslipRater::rateLevyByRoute(const AmerCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_LINESLIP.LEVYBYROUTE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoLineslipRater::rateDiscountByAge(const AmerCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_LINESLIP.DISCOUNTBYAGE", 1.25);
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

double AmerCargoLineslipRater::rateCommissionForTerm(const AmerCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_LINESLIP.COMMISSIONFORTERM", 0.95);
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

double AmerCargoLineslipRater::rateSurchargeByClass(const AmerCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_LINESLIP.SURCHARGEBYCLASS", 0.95);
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

double AmerCargoLineslipRater::rateLoadingByAge(const AmerCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_LINESLIP.LOADINGBYAGE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoLineslipRater::rateBrokerageForTerm(const AmerCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_LINESLIP.BROKERAGEFORTERM", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoLineslipRater::rateExcessByRoute(const AmerCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_LINESLIP.EXCESSBYROUTE", 0.95);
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

}  // namespace qnm::pricing
