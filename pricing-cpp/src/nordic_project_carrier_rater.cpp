// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectCarrierRater::NordicProjectCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project carrier");
    }
}

double NordicProjectCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectCarrierRater::baseRate(const NordicProjectCarrierInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_CARRIER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> NordicProjectCarrierRater::validate(const NordicProjectCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double NordicProjectCarrierRater::rateReserveByClass(const NordicProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CARRIER.RESERVEBYCLASS", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCarrierRater::rateReserve(const NordicProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CARRIER.RESERVE", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCarrierRater::rateReserveByRoute(const NordicProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CARRIER.RESERVEBYROUTE", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCarrierRater::rateReserveForTerm(const NordicProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CARRIER.RESERVEFORTERM", 1.00);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCarrierRater::rateLoadingForPeril(const NordicProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CARRIER.LOADINGFORPERIL", 1.25);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCarrierRater::rateDiscountByRoute(const NordicProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CARRIER.DISCOUNTBYROUTE", 1.10);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCarrierRater::rateCommissionByAge(const NordicProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CARRIER.COMMISSIONBYAGE", 0.95);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCarrierRater::rateBrokerage(const NordicProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CARRIER.BROKERAGE", 1.00);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
