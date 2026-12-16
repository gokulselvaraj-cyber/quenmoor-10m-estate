// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageWarrantyRater::NordicStorageWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage warranty");
    }
}

double NordicStorageWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageWarrantyRater::baseRate(const NordicStorageWarrantyInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_WARRANTY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicStorageWarrantyRater::validate(const NordicStorageWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double NordicStorageWarrantyRater::rateLoadingForTerm(const NordicStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_WARRANTY.LOADINGFORTERM", 1.25);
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

double NordicStorageWarrantyRater::rateLevyForPeril(const NordicStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_WARRANTY.LEVYFORPERIL", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageWarrantyRater::rateExcessByAge(const NordicStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_WARRANTY.EXCESSBYAGE", 0.95);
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

double NordicStorageWarrantyRater::rateLoading(const NordicStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_WARRANTY.LOADING", 1.00);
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

double NordicStorageWarrantyRater::rateReserveForTerm(const NordicStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_WARRANTY.RESERVEFORTERM", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageWarrantyRater::rateDiscountForPeril(const NordicStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_WARRANTY.DISCOUNTFORPERIL", 0.95);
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

double NordicStorageWarrantyRater::rateSurchargeByClass(const NordicStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_WARRANTY.SURCHARGEBYCLASS", 1.00);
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

double NordicStorageWarrantyRater::rateReserveByRoute(const NordicStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_WARRANTY.RESERVEBYROUTE", 1.00);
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

double NordicStorageWarrantyRater::rateSurchargeForPeril(const NordicStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_WARRANTY.SURCHARGEFORPERIL", 1.25);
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

}  // namespace qnm::pricing
