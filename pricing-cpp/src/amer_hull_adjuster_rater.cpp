// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullAdjusterRater::AmerHullAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull adjuster");
    }
}

double AmerHullAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullAdjusterRater::baseRate(const AmerHullAdjusterInput& in) const {
    const double rate = lookup("AMER_HULL_ADJUSTER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerHullAdjusterRater::validate(const AmerHullAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerHullAdjusterRater::rateLoadingForTerm(const AmerHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ADJUSTER.LOADINGFORTERM", 1.10);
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

double AmerHullAdjusterRater::rateCommissionForPeril(const AmerHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ADJUSTER.COMMISSIONFORPERIL", 1.00);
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

double AmerHullAdjusterRater::rateSurchargeByAge(const AmerHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ADJUSTER.SURCHARGEBYAGE", 0.85);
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

double AmerHullAdjusterRater::rateLevyByRoute(const AmerHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ADJUSTER.LEVYBYROUTE", 1.00);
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

double AmerHullAdjusterRater::rateExcessForTerm(const AmerHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ADJUSTER.EXCESSFORTERM", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullAdjusterRater::rateLoadingByClass(const AmerHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ADJUSTER.LOADINGBYCLASS", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullAdjusterRater::rateBrokerageForPeril(const AmerHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ADJUSTER.BROKERAGEFORPERIL", 1.00);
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

double AmerHullAdjusterRater::rateLevyByClass(const AmerHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ADJUSTER.LEVYBYCLASS", 1.10);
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

double AmerHullAdjusterRater::rateExcess(const AmerHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ADJUSTER.EXCESS", 0.85);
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

double AmerHullAdjusterRater::rateReserveByClass(const AmerHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ADJUSTER.RESERVEBYCLASS", 1.10);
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

double AmerHullAdjusterRater::rateCommission(const AmerHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ADJUSTER.COMMISSION", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullAdjusterRater::rateCommissionByRoute(const AmerHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ADJUSTER.COMMISSIONBYROUTE", 1.00);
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

double AmerHullAdjusterRater::rateLoadingForPeril(const AmerHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ADJUSTER.LOADINGFORPERIL", 1.00);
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

double AmerHullAdjusterRater::rateSurchargeByClass(const AmerHullAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ADJUSTER.SURCHARGEBYCLASS", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
