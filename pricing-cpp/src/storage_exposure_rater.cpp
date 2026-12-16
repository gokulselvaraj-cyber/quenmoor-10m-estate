// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageExposureRater::StorageExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage exposure");
    }
}

double StorageExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageExposureRater::baseRate(const StorageExposureInput& in) const {
    const double rate = lookup("STORAGE_EXPOSURE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> StorageExposureRater::validate(const StorageExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double StorageExposureRater::rateExcessByClass(const StorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXPOSURE.EXCESSBYCLASS", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageExposureRater::rateLoadingByRoute(const StorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXPOSURE.LOADINGBYROUTE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageExposureRater::rateLoadingForPeril(const StorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXPOSURE.LOADINGFORPERIL", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageExposureRater::rateDiscountByRoute(const StorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXPOSURE.DISCOUNTBYROUTE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageExposureRater::rateDiscountByClass(const StorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXPOSURE.DISCOUNTBYCLASS", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageExposureRater::rateCommissionByRoute(const StorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXPOSURE.COMMISSIONBYROUTE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageExposureRater::rateReserveByClass(const StorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXPOSURE.RESERVEBYCLASS", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageExposureRater::rateLoadingForTerm(const StorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXPOSURE.LOADINGFORTERM", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
