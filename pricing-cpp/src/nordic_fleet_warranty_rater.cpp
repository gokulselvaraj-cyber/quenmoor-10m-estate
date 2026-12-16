// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetWarrantyRater::NordicFleetWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet warranty");
    }
}

double NordicFleetWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetWarrantyRater::baseRate(const NordicFleetWarrantyInput& in) const {
    const double rate = lookup("NORDIC_FLEET_WARRANTY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicFleetWarrantyRater::validate(const NordicFleetWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double NordicFleetWarrantyRater::rateLevyByRoute(const NordicFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_WARRANTY.LEVYBYROUTE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetWarrantyRater::rateCommissionByAge(const NordicFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_WARRANTY.COMMISSIONBYAGE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetWarrantyRater::rateDiscountForTerm(const NordicFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_WARRANTY.DISCOUNTFORTERM", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetWarrantyRater::rateBrokerageByClass(const NordicFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_WARRANTY.BROKERAGEBYCLASS", 1.10);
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

double NordicFleetWarrantyRater::rateDiscount(const NordicFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_WARRANTY.DISCOUNT", 0.95);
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

double NordicFleetWarrantyRater::rateReserveForPeril(const NordicFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_WARRANTY.RESERVEFORPERIL", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetWarrantyRater::rateExcess(const NordicFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_WARRANTY.EXCESS", 1.25);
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

double NordicFleetWarrantyRater::rateLoadingByRoute(const NordicFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_WARRANTY.LOADINGBYROUTE", 1.25);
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

}  // namespace qnm::pricing
