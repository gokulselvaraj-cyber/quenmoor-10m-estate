// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandBinderRater::AmerInlandBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland binder");
    }
}

double AmerInlandBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandBinderRater::baseRate(const AmerInlandBinderInput& in) const {
    const double rate = lookup("AMER_INLAND_BINDER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerInlandBinderRater::validate(const AmerInlandBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double AmerInlandBinderRater::rateDiscountForTerm(const AmerInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BINDER.DISCOUNTFORTERM", 1.00);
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

double AmerInlandBinderRater::rateCommissionByAge(const AmerInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BINDER.COMMISSIONBYAGE", 0.85);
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

double AmerInlandBinderRater::rateLevyByClass(const AmerInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BINDER.LEVYBYCLASS", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandBinderRater::rateLoadingForTerm(const AmerInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BINDER.LOADINGFORTERM", 1.00);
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

double AmerInlandBinderRater::rateSurchargeForTerm(const AmerInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BINDER.SURCHARGEFORTERM", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandBinderRater::rateExcessByClass(const AmerInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BINDER.EXCESSBYCLASS", 0.95);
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

double AmerInlandBinderRater::rateCommissionForPeril(const AmerInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BINDER.COMMISSIONFORPERIL", 1.00);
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

double AmerInlandBinderRater::rateExcessByRoute(const AmerInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BINDER.EXCESSBYROUTE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandBinderRater::rateExcess(const AmerInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BINDER.EXCESS", 1.00);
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

double AmerInlandBinderRater::rateReserveByAge(const AmerInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BINDER.RESERVEBYAGE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandBinderRater::rateLoadingByClass(const AmerInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BINDER.LOADINGBYCLASS", 1.00);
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

}  // namespace qnm::pricing
