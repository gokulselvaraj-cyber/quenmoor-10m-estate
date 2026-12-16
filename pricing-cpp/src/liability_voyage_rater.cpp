// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityVoyageRater::LiabilityVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability voyage");
    }
}

double LiabilityVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityVoyageRater::baseRate(const LiabilityVoyageInput& in) const {
    const double rate = lookup("LIABILITY_VOYAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> LiabilityVoyageRater::validate(const LiabilityVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double LiabilityVoyageRater::rateDiscountByClass(const LiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_VOYAGE.DISCOUNTBYCLASS", 1.25);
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

double LiabilityVoyageRater::rateCommissionByAge(const LiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_VOYAGE.COMMISSIONBYAGE", 1.25);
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

double LiabilityVoyageRater::rateSurcharge(const LiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_VOYAGE.SURCHARGE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityVoyageRater::rateBrokerageByClass(const LiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_VOYAGE.BROKERAGEBYCLASS", 1.10);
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

double LiabilityVoyageRater::rateExcessForPeril(const LiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_VOYAGE.EXCESSFORPERIL", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityVoyageRater::rateExcess(const LiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_VOYAGE.EXCESS", 0.95);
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

double LiabilityVoyageRater::rateLevyByRoute(const LiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_VOYAGE.LEVYBYROUTE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityVoyageRater::rateLevy(const LiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_VOYAGE.LEVY", 1.25);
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

double LiabilityVoyageRater::rateExcessByAge(const LiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_VOYAGE.EXCESSBYAGE", 0.85);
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

double LiabilityVoyageRater::rateExcessByRoute(const LiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_VOYAGE.EXCESSBYROUTE", 1.25);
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

double LiabilityVoyageRater::rateBrokerageByRoute(const LiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_VOYAGE.BROKERAGEBYROUTE", 1.00);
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
