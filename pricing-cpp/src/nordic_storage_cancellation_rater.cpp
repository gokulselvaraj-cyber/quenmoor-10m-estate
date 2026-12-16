// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageCancellationRater::NordicStorageCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage cancellation");
    }
}

double NordicStorageCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageCancellationRater::baseRate(const NordicStorageCancellationInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_CANCELLATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicStorageCancellationRater::validate(const NordicStorageCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double NordicStorageCancellationRater::rateBrokerageByClass(const NordicStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CANCELLATION.BROKERAGEBYCLASS", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCancellationRater::rateExcessForTerm(const NordicStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CANCELLATION.EXCESSFORTERM", 1.00);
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

double NordicStorageCancellationRater::rateDiscountByRoute(const NordicStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CANCELLATION.DISCOUNTBYROUTE", 0.85);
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

double NordicStorageCancellationRater::rateDiscountByAge(const NordicStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CANCELLATION.DISCOUNTBYAGE", 1.10);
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

double NordicStorageCancellationRater::rateLevyByRoute(const NordicStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CANCELLATION.LEVYBYROUTE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCancellationRater::rateCommissionForPeril(const NordicStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CANCELLATION.COMMISSIONFORPERIL", 1.00);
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

double NordicStorageCancellationRater::rateSurchargeForTerm(const NordicStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CANCELLATION.SURCHARGEFORTERM", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCancellationRater::rateLevyByAge(const NordicStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CANCELLATION.LEVYBYAGE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCancellationRater::rateLevyForTerm(const NordicStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CANCELLATION.LEVYFORTERM", 0.95);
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

double NordicStorageCancellationRater::rateExcessByRoute(const NordicStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CANCELLATION.EXCESSBYROUTE", 0.95);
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

}  // namespace qnm::pricing
