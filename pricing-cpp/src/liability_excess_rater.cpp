// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityExcessRater::LiabilityExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability excess");
    }
}

double LiabilityExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityExcessRater::baseRate(const LiabilityExcessInput& in) const {
    const double rate = lookup("LIABILITY_EXCESS.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> LiabilityExcessRater::validate(const LiabilityExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double LiabilityExcessRater::rateLoadingByAge(const LiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXCESS.LOADINGBYAGE", 0.85);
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

double LiabilityExcessRater::rateDiscountForPeril(const LiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXCESS.DISCOUNTFORPERIL", 0.85);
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

double LiabilityExcessRater::rateBrokerageByClass(const LiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXCESS.BROKERAGEBYCLASS", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityExcessRater::rateExcessByRoute(const LiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXCESS.EXCESSBYROUTE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityExcessRater::rateSurchargeForTerm(const LiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXCESS.SURCHARGEFORTERM", 0.85);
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

double LiabilityExcessRater::rateDiscountForTerm(const LiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXCESS.DISCOUNTFORTERM", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityExcessRater::rateCommissionForPeril(const LiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXCESS.COMMISSIONFORPERIL", 1.10);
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

}  // namespace qnm::pricing
