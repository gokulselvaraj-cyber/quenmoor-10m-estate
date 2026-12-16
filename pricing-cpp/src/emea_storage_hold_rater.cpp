// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageHoldRater::EmeaStorageHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage hold");
    }
}

double EmeaStorageHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageHoldRater::baseRate(const EmeaStorageHoldInput& in) const {
    const double rate = lookup("EMEA_STORAGE_HOLD.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaStorageHoldRater::validate(const EmeaStorageHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double EmeaStorageHoldRater::rateBrokerage(const EmeaStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_HOLD.BROKERAGE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageHoldRater::rateCommissionForPeril(const EmeaStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_HOLD.COMMISSIONFORPERIL", 0.95);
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

double EmeaStorageHoldRater::rateLevy(const EmeaStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_HOLD.LEVY", 1.25);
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

double EmeaStorageHoldRater::rateExcessForPeril(const EmeaStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_HOLD.EXCESSFORPERIL", 1.00);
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

double EmeaStorageHoldRater::rateReserveForPeril(const EmeaStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_HOLD.RESERVEFORPERIL", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageHoldRater::rateReserveByClass(const EmeaStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_HOLD.RESERVEBYCLASS", 1.00);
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

double EmeaStorageHoldRater::rateLevyForPeril(const EmeaStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_HOLD.LEVYFORPERIL", 1.10);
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

double EmeaStorageHoldRater::rateDiscount(const EmeaStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_HOLD.DISCOUNT", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageHoldRater::rateReserveByAge(const EmeaStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_HOLD.RESERVEBYAGE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageHoldRater::rateCommissionByClass(const EmeaStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_HOLD.COMMISSIONBYCLASS", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageHoldRater::rateBrokerageForPeril(const EmeaStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_HOLD.BROKERAGEFORPERIL", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageHoldRater::rateLoadingByAge(const EmeaStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_HOLD.LOADINGBYAGE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
