// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectBordereauRater::IberiaProjectBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project bordereau");
    }
}

double IberiaProjectBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectBordereauRater::baseRate(const IberiaProjectBordereauInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_BORDEREAU.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaProjectBordereauRater::validate(const IberiaProjectBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double IberiaProjectBordereauRater::rateReserveForTerm(const IberiaProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_BORDEREAU.RESERVEFORTERM", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectBordereauRater::rateLevyByClass(const IberiaProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_BORDEREAU.LEVYBYCLASS", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectBordereauRater::rateLoadingByAge(const IberiaProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_BORDEREAU.LOADINGBYAGE", 0.85);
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

double IberiaProjectBordereauRater::rateBrokerageByAge(const IberiaProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_BORDEREAU.BROKERAGEBYAGE", 0.85);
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

double IberiaProjectBordereauRater::rateSurchargeForTerm(const IberiaProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_BORDEREAU.SURCHARGEFORTERM", 1.10);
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

double IberiaProjectBordereauRater::rateReserveForPeril(const IberiaProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_BORDEREAU.RESERVEFORPERIL", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectBordereauRater::rateCommissionByAge(const IberiaProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_BORDEREAU.COMMISSIONBYAGE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
