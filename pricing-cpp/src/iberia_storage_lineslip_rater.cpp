// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageLineslipRater::IberiaStorageLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage lineslip");
    }
}

double IberiaStorageLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageLineslipRater::baseRate(const IberiaStorageLineslipInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_LINESLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaStorageLineslipRater::validate(const IberiaStorageLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double IberiaStorageLineslipRater::rateExcessForTerm(const IberiaStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LINESLIP.EXCESSFORTERM", 1.00);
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

double IberiaStorageLineslipRater::rateLoadingByClass(const IberiaStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LINESLIP.LOADINGBYCLASS", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageLineslipRater::rateSurchargeForPeril(const IberiaStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LINESLIP.SURCHARGEFORPERIL", 1.25);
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

double IberiaStorageLineslipRater::rateBrokerage(const IberiaStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LINESLIP.BROKERAGE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageLineslipRater::rateBrokerageForTerm(const IberiaStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LINESLIP.BROKERAGEFORTERM", 0.95);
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

double IberiaStorageLineslipRater::rateLoadingForPeril(const IberiaStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LINESLIP.LOADINGFORPERIL", 1.10);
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

double IberiaStorageLineslipRater::rateReserveByClass(const IberiaStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_LINESLIP.RESERVEBYCLASS", 1.25);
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
