// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageInsuredRater::StorageInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage insured");
    }
}

double StorageInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageInsuredRater::baseRate(const StorageInsuredInput& in) const {
    const double rate = lookup("STORAGE_INSURED.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> StorageInsuredRater::validate(const StorageInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double StorageInsuredRater::rateReserveForTerm(const StorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INSURED.RESERVEFORTERM", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageInsuredRater::rateLoadingForTerm(const StorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INSURED.LOADINGFORTERM", 1.25);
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

double StorageInsuredRater::rateReserveByRoute(const StorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INSURED.RESERVEBYROUTE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageInsuredRater::rateBrokerageForPeril(const StorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INSURED.BROKERAGEFORPERIL", 1.10);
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
