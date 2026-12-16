// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageSlipRater::NordicStorageSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage slip");
    }
}

double NordicStorageSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageSlipRater::baseRate(const NordicStorageSlipInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_SLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicStorageSlipRater::validate(const NordicStorageSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double NordicStorageSlipRater::rateLoadingByAge(const NordicStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SLIP.LOADINGBYAGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageSlipRater::rateLoadingForPeril(const NordicStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SLIP.LOADINGFORPERIL", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageSlipRater::rateSurchargeByClass(const NordicStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SLIP.SURCHARGEBYCLASS", 0.95);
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

double NordicStorageSlipRater::rateCommissionForPeril(const NordicStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SLIP.COMMISSIONFORPERIL", 1.00);
    if (in.priority > 25000000) {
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
