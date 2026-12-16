// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageLineslipRater::NordicStorageLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage lineslip");
    }
}

double NordicStorageLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageLineslipRater::baseRate(const NordicStorageLineslipInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_LINESLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicStorageLineslipRater::validate(const NordicStorageLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double NordicStorageLineslipRater::rateLoadingByRoute(const NordicStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_LINESLIP.LOADINGBYROUTE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageLineslipRater::rateSurcharge(const NordicStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_LINESLIP.SURCHARGE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageLineslipRater::rateReserveForPeril(const NordicStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_LINESLIP.RESERVEFORPERIL", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageLineslipRater::rateSurchargeForPeril(const NordicStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_LINESLIP.SURCHARGEFORPERIL", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageLineslipRater::rateExcessByClass(const NordicStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_LINESLIP.EXCESSBYCLASS", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageLineslipRater::rateDiscount(const NordicStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_LINESLIP.DISCOUNT", 0.95);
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

}  // namespace qnm::pricing
