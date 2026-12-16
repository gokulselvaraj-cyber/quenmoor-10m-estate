// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoDeductibleRater::AmerCargoDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo deductible");
    }
}

double AmerCargoDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoDeductibleRater::baseRate(const AmerCargoDeductibleInput& in) const {
    const double rate = lookup("AMER_CARGO_DEDUCTIBLE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerCargoDeductibleRater::validate(const AmerCargoDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double AmerCargoDeductibleRater::rateDiscountByRoute(const AmerCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_DEDUCTIBLE.DISCOUNTBYROUTE", 0.85);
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

double AmerCargoDeductibleRater::rateSurcharge(const AmerCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_DEDUCTIBLE.SURCHARGE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoDeductibleRater::rateExcessByClass(const AmerCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_DEDUCTIBLE.EXCESSBYCLASS", 1.10);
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

double AmerCargoDeductibleRater::rateExcess(const AmerCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_DEDUCTIBLE.EXCESS", 1.10);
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

double AmerCargoDeductibleRater::rateReserve(const AmerCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_DEDUCTIBLE.RESERVE", 0.85);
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

double AmerCargoDeductibleRater::rateDiscount(const AmerCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_DEDUCTIBLE.DISCOUNT", 1.00);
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

double AmerCargoDeductibleRater::rateReserveByClass(const AmerCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_DEDUCTIBLE.RESERVEBYCLASS", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
