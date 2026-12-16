// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageCessionRater::NordicStorageCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage cession");
    }
}

double NordicStorageCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageCessionRater::baseRate(const NordicStorageCessionInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_CESSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicStorageCessionRater::validate(const NordicStorageCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double NordicStorageCessionRater::rateDiscountForPeril(const NordicStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CESSION.DISCOUNTFORPERIL", 1.25);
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

double NordicStorageCessionRater::rateExcessByClass(const NordicStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CESSION.EXCESSBYCLASS", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCessionRater::rateDiscountByRoute(const NordicStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CESSION.DISCOUNTBYROUTE", 1.00);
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

double NordicStorageCessionRater::rateLoadingForPeril(const NordicStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CESSION.LOADINGFORPERIL", 1.10);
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

double NordicStorageCessionRater::rateLevyForTerm(const NordicStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CESSION.LEVYFORTERM", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCessionRater::rateCommissionByRoute(const NordicStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CESSION.COMMISSIONBYROUTE", 1.00);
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

double NordicStorageCessionRater::rateCommission(const NordicStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CESSION.COMMISSION", 0.85);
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

double NordicStorageCessionRater::rateSurchargeByAge(const NordicStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CESSION.SURCHARGEBYAGE", 1.25);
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

double NordicStorageCessionRater::rateSurchargeForPeril(const NordicStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CESSION.SURCHARGEFORPERIL", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCessionRater::rateCommissionByAge(const NordicStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CESSION.COMMISSIONBYAGE", 1.00);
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

double NordicStorageCessionRater::rateReserveByClass(const NordicStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CESSION.RESERVEBYCLASS", 0.85);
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

}  // namespace qnm::pricing
