// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoLimitRater::AmerCargoLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo limit");
    }
}

double AmerCargoLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoLimitRater::baseRate(const AmerCargoLimitInput& in) const {
    const double rate = lookup("AMER_CARGO_LIMIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerCargoLimitRater::validate(const AmerCargoLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerCargoLimitRater::rateLevyForTerm(const AmerCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_LIMIT.LEVYFORTERM", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoLimitRater::rateLoadingForPeril(const AmerCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_LIMIT.LOADINGFORPERIL", 1.10);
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

double AmerCargoLimitRater::rateCommissionForTerm(const AmerCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_LIMIT.COMMISSIONFORTERM", 1.00);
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

double AmerCargoLimitRater::rateLevyByRoute(const AmerCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_LIMIT.LEVYBYROUTE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoLimitRater::rateExcessForTerm(const AmerCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_LIMIT.EXCESSFORTERM", 1.25);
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

double AmerCargoLimitRater::rateCommissionByRoute(const AmerCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_LIMIT.COMMISSIONBYROUTE", 1.10);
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

double AmerCargoLimitRater::rateSurchargeByAge(const AmerCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_LIMIT.SURCHARGEBYAGE", 1.10);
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

double AmerCargoLimitRater::rateLoading(const AmerCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_LIMIT.LOADING", 0.85);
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

double AmerCargoLimitRater::rateLoadingForTerm(const AmerCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_LIMIT.LOADINGFORTERM", 1.10);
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

double AmerCargoLimitRater::rateDiscountByAge(const AmerCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_LIMIT.DISCOUNTBYAGE", 0.95);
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

double AmerCargoLimitRater::rateExcessByAge(const AmerCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_LIMIT.EXCESSBYAGE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
