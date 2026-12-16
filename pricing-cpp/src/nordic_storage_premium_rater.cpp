// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStoragePremiumRater::NordicStoragePremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage premium");
    }
}

double NordicStoragePremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStoragePremiumRater::baseRate(const NordicStoragePremiumInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_PREMIUM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicStoragePremiumRater::validate(const NordicStoragePremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicStoragePremiumRater::rateCommissionForPeril(const NordicStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PREMIUM.COMMISSIONFORPERIL", 1.00);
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

double NordicStoragePremiumRater::rateLoadingForPeril(const NordicStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PREMIUM.LOADINGFORPERIL", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePremiumRater::rateLoadingByRoute(const NordicStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PREMIUM.LOADINGBYROUTE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePremiumRater::rateExcessByAge(const NordicStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PREMIUM.EXCESSBYAGE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePremiumRater::rateExcessByRoute(const NordicStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PREMIUM.EXCESSBYROUTE", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePremiumRater::rateCommissionByRoute(const NordicStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PREMIUM.COMMISSIONBYROUTE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePremiumRater::rateReserveByClass(const NordicStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PREMIUM.RESERVEBYCLASS", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePremiumRater::rateDiscountByRoute(const NordicStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PREMIUM.DISCOUNTBYROUTE", 1.00);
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

}  // namespace qnm::pricing
