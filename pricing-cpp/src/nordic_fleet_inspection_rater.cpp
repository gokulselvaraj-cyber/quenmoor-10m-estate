// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetInspectionRater::NordicFleetInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet inspection");
    }
}

double NordicFleetInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetInspectionRater::baseRate(const NordicFleetInspectionInput& in) const {
    const double rate = lookup("NORDIC_FLEET_INSPECTION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicFleetInspectionRater::validate(const NordicFleetInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double NordicFleetInspectionRater::rateDiscount(const NordicFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSPECTION.DISCOUNT", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetInspectionRater::rateLoading(const NordicFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSPECTION.LOADING", 1.25);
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

double NordicFleetInspectionRater::rateLoadingForPeril(const NordicFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSPECTION.LOADINGFORPERIL", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetInspectionRater::rateDiscountByRoute(const NordicFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSPECTION.DISCOUNTBYROUTE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
