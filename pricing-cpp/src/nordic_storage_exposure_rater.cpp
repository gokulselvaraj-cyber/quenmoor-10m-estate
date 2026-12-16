// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageExposureRater::NordicStorageExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage exposure");
    }
}

double NordicStorageExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageExposureRater::baseRate(const NordicStorageExposureInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_EXPOSURE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicStorageExposureRater::validate(const NordicStorageExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double NordicStorageExposureRater::rateReserveByRoute(const NordicStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXPOSURE.RESERVEBYROUTE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExposureRater::rateSurchargeForTerm(const NordicStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXPOSURE.SURCHARGEFORTERM", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExposureRater::rateReserveForPeril(const NordicStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXPOSURE.RESERVEFORPERIL", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExposureRater::rateExcessByAge(const NordicStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXPOSURE.EXCESSBYAGE", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExposureRater::rateDiscountByAge(const NordicStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXPOSURE.DISCOUNTBYAGE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExposureRater::rateCommissionForPeril(const NordicStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXPOSURE.COMMISSIONFORPERIL", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExposureRater::rateExcessForPeril(const NordicStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXPOSURE.EXCESSFORPERIL", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExposureRater::rateBrokerageByClass(const NordicStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXPOSURE.BROKERAGEBYCLASS", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExposureRater::rateDiscountForPeril(const NordicStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXPOSURE.DISCOUNTFORPERIL", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExposureRater::rateLevyForPeril(const NordicStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXPOSURE.LEVYFORPERIL", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExposureRater::rateDiscountByRoute(const NordicStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXPOSURE.DISCOUNTBYROUTE", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExposureRater::rateLevy(const NordicStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXPOSURE.LEVY", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExposureRater::rateSurcharge(const NordicStorageExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXPOSURE.SURCHARGE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
