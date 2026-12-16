// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectInspectionRater::ApacProjectInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project inspection");
    }
}

double ApacProjectInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectInspectionRater::baseRate(const ApacProjectInspectionInput& in) const {
    const double rate = lookup("APAC_PROJECT_INSPECTION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacProjectInspectionRater::validate(const ApacProjectInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double ApacProjectInspectionRater::rateReserve(const ApacProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INSPECTION.RESERVE", 1.25);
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

double ApacProjectInspectionRater::rateLevyByAge(const ApacProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INSPECTION.LEVYBYAGE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectInspectionRater::rateLevy(const ApacProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INSPECTION.LEVY", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectInspectionRater::rateLevyByClass(const ApacProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INSPECTION.LEVYBYCLASS", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectInspectionRater::rateExcessByRoute(const ApacProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INSPECTION.EXCESSBYROUTE", 1.00);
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

double ApacProjectInspectionRater::rateExcessByAge(const ApacProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INSPECTION.EXCESSBYAGE", 0.95);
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

double ApacProjectInspectionRater::rateBrokerageByRoute(const ApacProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INSPECTION.BROKERAGEBYROUTE", 1.10);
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

}  // namespace qnm::pricing
