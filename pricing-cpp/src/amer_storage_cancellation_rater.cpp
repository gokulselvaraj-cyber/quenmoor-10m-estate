// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageCancellationRater::AmerStorageCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage cancellation");
    }
}

double AmerStorageCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageCancellationRater::baseRate(const AmerStorageCancellationInput& in) const {
    const double rate = lookup("AMER_STORAGE_CANCELLATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerStorageCancellationRater::validate(const AmerStorageCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double AmerStorageCancellationRater::rateCommissionByClass(const AmerStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CANCELLATION.COMMISSIONBYCLASS", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageCancellationRater::rateSurchargeByAge(const AmerStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CANCELLATION.SURCHARGEBYAGE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageCancellationRater::rateReserveByClass(const AmerStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CANCELLATION.RESERVEBYCLASS", 1.25);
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

double AmerStorageCancellationRater::rateSurcharge(const AmerStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CANCELLATION.SURCHARGE", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageCancellationRater::rateExcessByClass(const AmerStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CANCELLATION.EXCESSBYCLASS", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageCancellationRater::rateDiscountByClass(const AmerStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CANCELLATION.DISCOUNTBYCLASS", 0.95);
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

double AmerStorageCancellationRater::rateBrokerage(const AmerStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CANCELLATION.BROKERAGE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageCancellationRater::rateExcessForPeril(const AmerStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CANCELLATION.EXCESSFORPERIL", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageCancellationRater::rateLevy(const AmerStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CANCELLATION.LEVY", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageCancellationRater::rateLoadingByRoute(const AmerStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CANCELLATION.LOADINGBYROUTE", 1.25);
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

double AmerStorageCancellationRater::rateSurchargeByRoute(const AmerStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CANCELLATION.SURCHARGEBYROUTE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageCancellationRater::rateCommissionByAge(const AmerStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CANCELLATION.COMMISSIONBYAGE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageCancellationRater::rateLoading(const AmerStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CANCELLATION.LOADING", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
