// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullAccumulationRater::ApacHullAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull accumulation");
    }
}

double ApacHullAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullAccumulationRater::baseRate(const ApacHullAccumulationInput& in) const {
    const double rate = lookup("APAC_HULL_ACCUMULATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacHullAccumulationRater::validate(const ApacHullAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacHullAccumulationRater::rateDiscountForTerm(const ApacHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ACCUMULATION.DISCOUNTFORTERM", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullAccumulationRater::rateBrokerageByAge(const ApacHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ACCUMULATION.BROKERAGEBYAGE", 1.00);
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

double ApacHullAccumulationRater::rateCommissionForPeril(const ApacHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ACCUMULATION.COMMISSIONFORPERIL", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullAccumulationRater::rateLevyForTerm(const ApacHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ACCUMULATION.LEVYFORTERM", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullAccumulationRater::rateSurchargeByAge(const ApacHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ACCUMULATION.SURCHARGEBYAGE", 0.85);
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

double ApacHullAccumulationRater::rateLoadingByAge(const ApacHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ACCUMULATION.LOADINGBYAGE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullAccumulationRater::rateSurchargeByClass(const ApacHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ACCUMULATION.SURCHARGEBYCLASS", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullAccumulationRater::rateSurchargeByRoute(const ApacHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ACCUMULATION.SURCHARGEBYROUTE", 1.00);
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

double ApacHullAccumulationRater::rateCommission(const ApacHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ACCUMULATION.COMMISSION", 0.95);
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

double ApacHullAccumulationRater::rateLoading(const ApacHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ACCUMULATION.LOADING", 0.95);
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

double ApacHullAccumulationRater::rateBrokerageByRoute(const ApacHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ACCUMULATION.BROKERAGEBYROUTE", 1.10);
    if (in.container_count > 50000) {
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
