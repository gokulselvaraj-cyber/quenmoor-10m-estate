// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineCancellationRater::AmerMarineCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine cancellation");
    }
}

double AmerMarineCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineCancellationRater::baseRate(const AmerMarineCancellationInput& in) const {
    const double rate = lookup("AMER_MARINE_CANCELLATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerMarineCancellationRater::validate(const AmerMarineCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double AmerMarineCancellationRater::rateDiscountForTerm(const AmerMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CANCELLATION.DISCOUNTFORTERM", 0.95);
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

double AmerMarineCancellationRater::rateCommissionByClass(const AmerMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CANCELLATION.COMMISSIONBYCLASS", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCancellationRater::rateDiscount(const AmerMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CANCELLATION.DISCOUNT", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCancellationRater::rateBrokerageForTerm(const AmerMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CANCELLATION.BROKERAGEFORTERM", 0.85);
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

double AmerMarineCancellationRater::rateCommission(const AmerMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CANCELLATION.COMMISSION", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCancellationRater::rateExcessByRoute(const AmerMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CANCELLATION.EXCESSBYROUTE", 1.10);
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

double AmerMarineCancellationRater::rateCommissionByRoute(const AmerMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CANCELLATION.COMMISSIONBYROUTE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCancellationRater::rateReserveByClass(const AmerMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CANCELLATION.RESERVEBYCLASS", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCancellationRater::rateReserveByAge(const AmerMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CANCELLATION.RESERVEBYAGE", 0.95);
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

double AmerMarineCancellationRater::rateSurcharge(const AmerMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CANCELLATION.SURCHARGE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCancellationRater::rateLevyByClass(const AmerMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CANCELLATION.LEVYBYCLASS", 1.00);
    if (in.net_amount > 50000) {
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
