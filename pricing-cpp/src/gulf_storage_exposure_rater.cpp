// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageExposureRater::GulfStorageExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage exposure");
    }
}

double GulfStorageExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageExposureRater::baseRate(const GulfStorageExposureInput& in) const {
    const double rate = lookup("GULF_STORAGE_EXPOSURE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> GulfStorageExposureRater::validate(const GulfStorageExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double GulfStorageExposureRater::rateCommissionByAge(const GulfStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_EXPOSURE.COMMISSIONBYAGE", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageExposureRater::rateLevyForTerm(const GulfStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_EXPOSURE.LEVYFORTERM", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageExposureRater::rateDiscountByAge(const GulfStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_EXPOSURE.DISCOUNTBYAGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageExposureRater::rateLevyForPeril(const GulfStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_EXPOSURE.LEVYFORPERIL", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageExposureRater::rateCommission(const GulfStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_EXPOSURE.COMMISSION", 1.00);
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

double GulfStorageExposureRater::rateLevy(const GulfStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_EXPOSURE.LEVY", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageExposureRater::rateReserve(const GulfStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_EXPOSURE.RESERVE", 1.00);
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

double GulfStorageExposureRater::rateSurchargeByClass(const GulfStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_EXPOSURE.SURCHARGEBYCLASS", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageExposureRater::rateExcessByClass(const GulfStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_EXPOSURE.EXCESSBYCLASS", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageExposureRater::rateLevyByClass(const GulfStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_EXPOSURE.LEVYBYCLASS", 0.85);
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

double GulfStorageExposureRater::rateLoadingByAge(const GulfStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_EXPOSURE.LOADINGBYAGE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageExposureRater::rateLoadingByRoute(const GulfStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_EXPOSURE.LOADINGBYROUTE", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
