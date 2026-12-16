// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStoragePaymentRater::NordicStoragePaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage payment");
    }
}

double NordicStoragePaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStoragePaymentRater::baseRate(const NordicStoragePaymentInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_PAYMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicStoragePaymentRater::validate(const NordicStoragePaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double NordicStoragePaymentRater::rateBrokerageForPeril(const NordicStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PAYMENT.BROKERAGEFORPERIL", 1.00);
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

double NordicStoragePaymentRater::rateBrokerageByAge(const NordicStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PAYMENT.BROKERAGEBYAGE", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePaymentRater::rateBrokerageForTerm(const NordicStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PAYMENT.BROKERAGEFORTERM", 0.95);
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

double NordicStoragePaymentRater::rateLevyForPeril(const NordicStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PAYMENT.LEVYFORPERIL", 1.00);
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

double NordicStoragePaymentRater::rateLevyByClass(const NordicStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PAYMENT.LEVYBYCLASS", 1.10);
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

double NordicStoragePaymentRater::rateLoadingByRoute(const NordicStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PAYMENT.LOADINGBYROUTE", 1.00);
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

double NordicStoragePaymentRater::rateLoadingByAge(const NordicStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PAYMENT.LOADINGBYAGE", 1.10);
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

}  // namespace qnm::pricing
