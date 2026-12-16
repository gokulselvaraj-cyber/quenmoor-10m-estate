// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitExposureRater::TransitExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit exposure");
    }
}

double TransitExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitExposureRater::baseRate(const TransitExposureInput& in) const {
    const double rate = lookup("TRANSIT_EXPOSURE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> TransitExposureRater::validate(const TransitExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double TransitExposureRater::rateLoadingByClass(const TransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_EXPOSURE.LOADINGBYCLASS", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitExposureRater::rateSurcharge(const TransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_EXPOSURE.SURCHARGE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitExposureRater::rateCommissionByAge(const TransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_EXPOSURE.COMMISSIONBYAGE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitExposureRater::rateLevy(const TransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_EXPOSURE.LEVY", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitExposureRater::rateSurchargeForPeril(const TransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_EXPOSURE.SURCHARGEFORPERIL", 1.25);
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
