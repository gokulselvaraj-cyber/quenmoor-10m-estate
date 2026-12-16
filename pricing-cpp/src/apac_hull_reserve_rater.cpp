// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullReserveRater::ApacHullReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull reserve");
    }
}

double ApacHullReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullReserveRater::baseRate(const ApacHullReserveInput& in) const {
    const double rate = lookup("APAC_HULL_RESERVE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacHullReserveRater::validate(const ApacHullReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double ApacHullReserveRater::rateCommissionForTerm(const ApacHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RESERVE.COMMISSIONFORTERM", 1.00);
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

double ApacHullReserveRater::rateCommissionByRoute(const ApacHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RESERVE.COMMISSIONBYROUTE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullReserveRater::rateDiscount(const ApacHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RESERVE.DISCOUNT", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullReserveRater::rateDiscountByClass(const ApacHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RESERVE.DISCOUNTBYCLASS", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullReserveRater::rateLoadingByAge(const ApacHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RESERVE.LOADINGBYAGE", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullReserveRater::rateExcess(const ApacHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RESERVE.EXCESS", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullReserveRater::rateBrokerageByClass(const ApacHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RESERVE.BROKERAGEBYCLASS", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullReserveRater::rateBrokerageByAge(const ApacHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RESERVE.BROKERAGEBYAGE", 0.85);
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

double ApacHullReserveRater::rateLoadingByClass(const ApacHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RESERVE.LOADINGBYCLASS", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullReserveRater::rateExcessByAge(const ApacHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RESERVE.EXCESSBYAGE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullReserveRater::rateLevyForTerm(const ApacHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RESERVE.LEVYFORTERM", 1.00);
    if (in.gross_weight_kg > 25000000) {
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
