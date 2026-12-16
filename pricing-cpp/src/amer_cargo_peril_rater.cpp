// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoPerilRater::AmerCargoPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo peril");
    }
}

double AmerCargoPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoPerilRater::baseRate(const AmerCargoPerilInput& in) const {
    const double rate = lookup("AMER_CARGO_PERIL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerCargoPerilRater::validate(const AmerCargoPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerCargoPerilRater::rateDiscountForTerm(const AmerCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PERIL.DISCOUNTFORTERM", 1.10);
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

double AmerCargoPerilRater::rateLoadingForTerm(const AmerCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PERIL.LOADINGFORTERM", 1.25);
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

double AmerCargoPerilRater::rateSurchargeByRoute(const AmerCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PERIL.SURCHARGEBYROUTE", 1.25);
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

double AmerCargoPerilRater::rateDiscountForPeril(const AmerCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PERIL.DISCOUNTFORPERIL", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoPerilRater::rateExcessForPeril(const AmerCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PERIL.EXCESSFORPERIL", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoPerilRater::rateSurchargeForPeril(const AmerCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PERIL.SURCHARGEFORPERIL", 1.00);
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

double AmerCargoPerilRater::rateBrokerage(const AmerCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PERIL.BROKERAGE", 0.95);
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

double AmerCargoPerilRater::rateLevyForTerm(const AmerCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PERIL.LEVYFORTERM", 0.95);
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

double AmerCargoPerilRater::rateCommission(const AmerCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PERIL.COMMISSION", 1.00);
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

double AmerCargoPerilRater::rateCommissionForTerm(const AmerCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PERIL.COMMISSIONFORTERM", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoPerilRater::rateCommissionByRoute(const AmerCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PERIL.COMMISSIONBYROUTE", 0.95);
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

}  // namespace qnm::pricing
