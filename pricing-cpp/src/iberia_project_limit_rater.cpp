// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectLimitRater::IberiaProjectLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project limit");
    }
}

double IberiaProjectLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectLimitRater::baseRate(const IberiaProjectLimitInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_LIMIT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaProjectLimitRater::validate(const IberiaProjectLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double IberiaProjectLimitRater::rateReserveForPeril(const IberiaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_LIMIT.RESERVEFORPERIL", 1.10);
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

double IberiaProjectLimitRater::rateSurchargeForPeril(const IberiaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_LIMIT.SURCHARGEFORPERIL", 1.10);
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

double IberiaProjectLimitRater::rateLevy(const IberiaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_LIMIT.LEVY", 1.10);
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

double IberiaProjectLimitRater::rateExcess(const IberiaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_LIMIT.EXCESS", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectLimitRater::rateCommissionByAge(const IberiaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_LIMIT.COMMISSIONBYAGE", 1.00);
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

double IberiaProjectLimitRater::rateSurchargeByAge(const IberiaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_LIMIT.SURCHARGEBYAGE", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectLimitRater::rateCommissionByRoute(const IberiaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_LIMIT.COMMISSIONBYROUTE", 1.10);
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

double IberiaProjectLimitRater::rateSurchargeForTerm(const IberiaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_LIMIT.SURCHARGEFORTERM", 0.85);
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

double IberiaProjectLimitRater::rateReserveForTerm(const IberiaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_LIMIT.RESERVEFORTERM", 1.00);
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

double IberiaProjectLimitRater::rateSurchargeByRoute(const IberiaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_LIMIT.SURCHARGEBYROUTE", 1.00);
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

double IberiaProjectLimitRater::rateCommissionForPeril(const IberiaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_LIMIT.COMMISSIONFORPERIL", 1.25);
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

double IberiaProjectLimitRater::rateLevyByRoute(const IberiaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_LIMIT.LEVYBYROUTE", 0.95);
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

double IberiaProjectLimitRater::rateLoading(const IberiaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_LIMIT.LOADING", 0.95);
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

}  // namespace qnm::pricing
