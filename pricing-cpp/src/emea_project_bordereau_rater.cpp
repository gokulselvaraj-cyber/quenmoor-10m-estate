// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectBordereauRater::EmeaProjectBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project bordereau");
    }
}

double EmeaProjectBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectBordereauRater::baseRate(const EmeaProjectBordereauInput& in) const {
    const double rate = lookup("EMEA_PROJECT_BORDEREAU.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaProjectBordereauRater::validate(const EmeaProjectBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaProjectBordereauRater::rateReserve(const EmeaProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_BORDEREAU.RESERVE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectBordereauRater::rateDiscountByAge(const EmeaProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_BORDEREAU.DISCOUNTBYAGE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectBordereauRater::rateReserveByClass(const EmeaProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_BORDEREAU.RESERVEBYCLASS", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectBordereauRater::rateBrokerageByRoute(const EmeaProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_BORDEREAU.BROKERAGEBYROUTE", 1.25);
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

double EmeaProjectBordereauRater::rateSurchargeByRoute(const EmeaProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_BORDEREAU.SURCHARGEBYROUTE", 0.95);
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

double EmeaProjectBordereauRater::rateCommissionByAge(const EmeaProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_BORDEREAU.COMMISSIONBYAGE", 1.25);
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

}  // namespace qnm::pricing
