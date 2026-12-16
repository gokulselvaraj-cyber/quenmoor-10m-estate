// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageCarrierRater::GulfStorageCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage carrier");
    }
}

double GulfStorageCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageCarrierRater::baseRate(const GulfStorageCarrierInput& in) const {
    const double rate = lookup("GULF_STORAGE_CARRIER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfStorageCarrierRater::validate(const GulfStorageCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double GulfStorageCarrierRater::rateLevyByClass(const GulfStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CARRIER.LEVYBYCLASS", 1.25);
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

double GulfStorageCarrierRater::rateBrokerageByClass(const GulfStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CARRIER.BROKERAGEBYCLASS", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageCarrierRater::rateReserveForTerm(const GulfStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CARRIER.RESERVEFORTERM", 0.85);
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

double GulfStorageCarrierRater::rateLoadingByRoute(const GulfStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CARRIER.LOADINGBYROUTE", 1.10);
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

double GulfStorageCarrierRater::rateBrokerageByRoute(const GulfStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CARRIER.BROKERAGEBYROUTE", 0.85);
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

double GulfStorageCarrierRater::rateDiscountByAge(const GulfStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CARRIER.DISCOUNTBYAGE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageCarrierRater::rateExcessForTerm(const GulfStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CARRIER.EXCESSFORTERM", 0.85);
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

double GulfStorageCarrierRater::rateLoadingByClass(const GulfStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CARRIER.LOADINGBYCLASS", 1.00);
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
