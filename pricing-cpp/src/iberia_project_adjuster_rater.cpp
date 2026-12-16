// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectAdjusterRater::IberiaProjectAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project adjuster");
    }
}

double IberiaProjectAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectAdjusterRater::baseRate(const IberiaProjectAdjusterInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_ADJUSTER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaProjectAdjusterRater::validate(const IberiaProjectAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double IberiaProjectAdjusterRater::rateLevyForTerm(const IberiaProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ADJUSTER.LEVYFORTERM", 1.00);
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

double IberiaProjectAdjusterRater::rateBrokerageForPeril(const IberiaProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ADJUSTER.BROKERAGEFORPERIL", 0.95);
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

double IberiaProjectAdjusterRater::rateCommissionByRoute(const IberiaProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ADJUSTER.COMMISSIONBYROUTE", 1.25);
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

double IberiaProjectAdjusterRater::rateBrokerageByAge(const IberiaProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ADJUSTER.BROKERAGEBYAGE", 1.00);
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

double IberiaProjectAdjusterRater::rateLevyByAge(const IberiaProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ADJUSTER.LEVYBYAGE", 1.10);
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

double IberiaProjectAdjusterRater::rateCommission(const IberiaProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ADJUSTER.COMMISSION", 1.00);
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

double IberiaProjectAdjusterRater::rateCommissionByAge(const IberiaProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ADJUSTER.COMMISSIONBYAGE", 0.85);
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

double IberiaProjectAdjusterRater::rateSurchargeByRoute(const IberiaProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ADJUSTER.SURCHARGEBYROUTE", 0.85);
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

double IberiaProjectAdjusterRater::rateLoadingByClass(const IberiaProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ADJUSTER.LOADINGBYCLASS", 1.10);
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

double IberiaProjectAdjusterRater::rateCommissionByClass(const IberiaProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ADJUSTER.COMMISSIONBYCLASS", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
