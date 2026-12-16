// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullExclusionRater::IberiaHullExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull exclusion");
    }
}

double IberiaHullExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullExclusionRater::baseRate(const IberiaHullExclusionInput& in) const {
    const double rate = lookup("IBERIA_HULL_EXCLUSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaHullExclusionRater::validate(const IberiaHullExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double IberiaHullExclusionRater::rateSurchargeByAge(const IberiaHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCLUSION.SURCHARGEBYAGE", 1.00);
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

double IberiaHullExclusionRater::rateReserveForPeril(const IberiaHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCLUSION.RESERVEFORPERIL", 1.00);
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

double IberiaHullExclusionRater::rateBrokerageByRoute(const IberiaHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCLUSION.BROKERAGEBYROUTE", 1.25);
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

double IberiaHullExclusionRater::rateLevyByClass(const IberiaHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCLUSION.LEVYBYCLASS", 1.00);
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

double IberiaHullExclusionRater::rateBrokerageByAge(const IberiaHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCLUSION.BROKERAGEBYAGE", 1.10);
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

double IberiaHullExclusionRater::rateBrokerageByClass(const IberiaHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCLUSION.BROKERAGEBYCLASS", 1.00);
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

double IberiaHullExclusionRater::rateReserveByAge(const IberiaHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCLUSION.RESERVEBYAGE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullExclusionRater::rateSurchargeForTerm(const IberiaHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCLUSION.SURCHARGEFORTERM", 1.25);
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

double IberiaHullExclusionRater::rateLoadingByRoute(const IberiaHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCLUSION.LOADINGBYROUTE", 0.85);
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

double IberiaHullExclusionRater::rateLoadingByAge(const IberiaHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCLUSION.LOADINGBYAGE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullExclusionRater::rateExcessForTerm(const IberiaHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCLUSION.EXCESSFORTERM", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullExclusionRater::rateCommissionForPeril(const IberiaHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCLUSION.COMMISSIONFORPERIL", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullExclusionRater::rateLoading(const IberiaHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCLUSION.LOADING", 0.95);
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

double IberiaHullExclusionRater::rateBrokerage(const IberiaHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCLUSION.BROKERAGE", 1.10);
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

}  // namespace qnm::pricing
