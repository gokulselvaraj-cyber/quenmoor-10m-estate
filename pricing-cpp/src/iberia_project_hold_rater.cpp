// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectHoldRater::IberiaProjectHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project hold");
    }
}

double IberiaProjectHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectHoldRater::baseRate(const IberiaProjectHoldInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_HOLD.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaProjectHoldRater::validate(const IberiaProjectHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double IberiaProjectHoldRater::rateBrokerageForTerm(const IberiaProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_HOLD.BROKERAGEFORTERM", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectHoldRater::rateLoading(const IberiaProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_HOLD.LOADING", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectHoldRater::rateCommission(const IberiaProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_HOLD.COMMISSION", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectHoldRater::rateExcessByAge(const IberiaProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_HOLD.EXCESSBYAGE", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectHoldRater::rateReserveByAge(const IberiaProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_HOLD.RESERVEBYAGE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectHoldRater::rateExcessForTerm(const IberiaProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_HOLD.EXCESSFORTERM", 1.10);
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

}  // namespace qnm::pricing
