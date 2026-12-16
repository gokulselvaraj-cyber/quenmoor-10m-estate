// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageCarrierRater::IberiaStorageCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage carrier");
    }
}

double IberiaStorageCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageCarrierRater::baseRate(const IberiaStorageCarrierInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_CARRIER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaStorageCarrierRater::validate(const IberiaStorageCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double IberiaStorageCarrierRater::rateLoadingByRoute(const IberiaStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CARRIER.LOADINGBYROUTE", 1.10);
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

double IberiaStorageCarrierRater::rateReserveByClass(const IberiaStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CARRIER.RESERVEBYCLASS", 1.00);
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

double IberiaStorageCarrierRater::rateLevyForPeril(const IberiaStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CARRIER.LEVYFORPERIL", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCarrierRater::rateCommissionForPeril(const IberiaStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CARRIER.COMMISSIONFORPERIL", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCarrierRater::rateExcessForPeril(const IberiaStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CARRIER.EXCESSFORPERIL", 1.00);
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

double IberiaStorageCarrierRater::rateLevyByAge(const IberiaStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CARRIER.LEVYBYAGE", 0.95);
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

double IberiaStorageCarrierRater::rateDiscountForPeril(const IberiaStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CARRIER.DISCOUNTFORPERIL", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCarrierRater::rateDiscount(const IberiaStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CARRIER.DISCOUNT", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCarrierRater::rateDiscountByAge(const IberiaStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CARRIER.DISCOUNTBYAGE", 1.10);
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

double IberiaStorageCarrierRater::rateCommissionByClass(const IberiaStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CARRIER.COMMISSIONBYCLASS", 1.25);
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

double IberiaStorageCarrierRater::rateCommissionByAge(const IberiaStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CARRIER.COMMISSIONBYAGE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
