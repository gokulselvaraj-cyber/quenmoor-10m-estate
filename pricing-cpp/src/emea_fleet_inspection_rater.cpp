// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetInspectionRater::EmeaFleetInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet inspection");
    }
}

double EmeaFleetInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetInspectionRater::baseRate(const EmeaFleetInspectionInput& in) const {
    const double rate = lookup("EMEA_FLEET_INSPECTION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaFleetInspectionRater::validate(const EmeaFleetInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double EmeaFleetInspectionRater::rateDiscountForTerm(const EmeaFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INSPECTION.DISCOUNTFORTERM", 1.00);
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

double EmeaFleetInspectionRater::rateExcessByClass(const EmeaFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INSPECTION.EXCESSBYCLASS", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetInspectionRater::rateReserveForPeril(const EmeaFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INSPECTION.RESERVEFORPERIL", 0.85);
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

double EmeaFleetInspectionRater::rateReserveByRoute(const EmeaFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INSPECTION.RESERVEBYROUTE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
