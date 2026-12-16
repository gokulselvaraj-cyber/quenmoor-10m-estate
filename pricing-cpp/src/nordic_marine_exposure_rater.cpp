// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineExposureRater::NordicMarineExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine exposure");
    }
}

double NordicMarineExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineExposureRater::baseRate(const NordicMarineExposureInput& in) const {
    const double rate = lookup("NORDIC_MARINE_EXPOSURE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicMarineExposureRater::validate(const NordicMarineExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double NordicMarineExposureRater::rateSurchargeByClass(const NordicMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_EXPOSURE.SURCHARGEBYCLASS", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineExposureRater::rateLoadingByRoute(const NordicMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_EXPOSURE.LOADINGBYROUTE", 1.25);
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

double NordicMarineExposureRater::rateDiscountForPeril(const NordicMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_EXPOSURE.DISCOUNTFORPERIL", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineExposureRater::rateCommission(const NordicMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_EXPOSURE.COMMISSION", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
