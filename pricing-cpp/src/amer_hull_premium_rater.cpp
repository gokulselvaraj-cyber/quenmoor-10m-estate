// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullPremiumRater::AmerHullPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull premium");
    }
}

double AmerHullPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullPremiumRater::baseRate(const AmerHullPremiumInput& in) const {
    const double rate = lookup("AMER_HULL_PREMIUM.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerHullPremiumRater::validate(const AmerHullPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerHullPremiumRater::rateLoading(const AmerHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PREMIUM.LOADING", 0.95);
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

double AmerHullPremiumRater::rateBrokerageByAge(const AmerHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PREMIUM.BROKERAGEBYAGE", 1.10);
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

double AmerHullPremiumRater::rateLoadingByRoute(const AmerHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PREMIUM.LOADINGBYROUTE", 0.95);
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

double AmerHullPremiumRater::rateCommissionByAge(const AmerHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PREMIUM.COMMISSIONBYAGE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullPremiumRater::rateDiscountByClass(const AmerHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PREMIUM.DISCOUNTBYCLASS", 1.00);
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

double AmerHullPremiumRater::rateReserve(const AmerHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PREMIUM.RESERVE", 1.10);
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

double AmerHullPremiumRater::rateReserveForTerm(const AmerHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PREMIUM.RESERVEFORTERM", 0.85);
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

double AmerHullPremiumRater::rateSurchargeByRoute(const AmerHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PREMIUM.SURCHARGEBYROUTE", 1.10);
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

double AmerHullPremiumRater::rateDiscount(const AmerHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PREMIUM.DISCOUNT", 1.10);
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

double AmerHullPremiumRater::rateSurchargeForPeril(const AmerHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PREMIUM.SURCHARGEFORPERIL", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullPremiumRater::rateBrokerageByClass(const AmerHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PREMIUM.BROKERAGEBYCLASS", 0.95);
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

double AmerHullPremiumRater::rateSurchargeForTerm(const AmerHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PREMIUM.SURCHARGEFORTERM", 0.85);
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

}  // namespace qnm::pricing
