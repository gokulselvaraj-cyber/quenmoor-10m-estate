// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineInspectionRater::AmerMarineInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine inspection");
    }
}

double AmerMarineInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineInspectionRater::baseRate(const AmerMarineInspectionInput& in) const {
    const double rate = lookup("AMER_MARINE_INSPECTION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerMarineInspectionRater::validate(const AmerMarineInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerMarineInspectionRater::rateBrokerageByClass(const AmerMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INSPECTION.BROKERAGEBYCLASS", 0.95);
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

double AmerMarineInspectionRater::rateReserveForPeril(const AmerMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INSPECTION.RESERVEFORPERIL", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineInspectionRater::rateBrokerageByAge(const AmerMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INSPECTION.BROKERAGEBYAGE", 1.25);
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

double AmerMarineInspectionRater::rateLoadingByRoute(const AmerMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INSPECTION.LOADINGBYROUTE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineInspectionRater::rateCommissionForTerm(const AmerMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INSPECTION.COMMISSIONFORTERM", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
