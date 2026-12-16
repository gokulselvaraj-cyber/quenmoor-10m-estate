// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandCarrierRater::NordicInlandCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland carrier");
    }
}

double NordicInlandCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandCarrierRater::baseRate(const NordicInlandCarrierInput& in) const {
    const double rate = lookup("NORDIC_INLAND_CARRIER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicInlandCarrierRater::validate(const NordicInlandCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double NordicInlandCarrierRater::rateReserveForPeril(const NordicInlandCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CARRIER.RESERVEFORPERIL", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCarrierRater::rateLevyForPeril(const NordicInlandCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CARRIER.LEVYFORPERIL", 0.85);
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

double NordicInlandCarrierRater::rateReserveByAge(const NordicInlandCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CARRIER.RESERVEBYAGE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCarrierRater::rateExcessByRoute(const NordicInlandCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CARRIER.EXCESSBYROUTE", 0.85);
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
