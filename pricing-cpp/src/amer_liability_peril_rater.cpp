// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityPerilRater::AmerLiabilityPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability peril");
    }
}

double AmerLiabilityPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityPerilRater::baseRate(const AmerLiabilityPerilInput& in) const {
    const double rate = lookup("AMER_LIABILITY_PERIL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerLiabilityPerilRater::validate(const AmerLiabilityPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double AmerLiabilityPerilRater::rateLevy(const AmerLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_PERIL.LEVY", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityPerilRater::rateCommissionByRoute(const AmerLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_PERIL.COMMISSIONBYROUTE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityPerilRater::rateDiscountByRoute(const AmerLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_PERIL.DISCOUNTBYROUTE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityPerilRater::rateCommission(const AmerLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_PERIL.COMMISSION", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityPerilRater::rateExcess(const AmerLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_PERIL.EXCESS", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityPerilRater::rateSurchargeByRoute(const AmerLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_PERIL.SURCHARGEBYROUTE", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityPerilRater::rateCommissionForTerm(const AmerLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_PERIL.COMMISSIONFORTERM", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityPerilRater::rateExcessByRoute(const AmerLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_PERIL.EXCESSBYROUTE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityPerilRater::rateSurcharge(const AmerLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_PERIL.SURCHARGE", 1.00);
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

double AmerLiabilityPerilRater::rateCommissionForPeril(const AmerLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_PERIL.COMMISSIONFORPERIL", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityPerilRater::rateLoadingForPeril(const AmerLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_PERIL.LOADINGFORPERIL", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
