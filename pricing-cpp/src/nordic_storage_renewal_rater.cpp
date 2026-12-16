// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageRenewalRater::NordicStorageRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage renewal");
    }
}

double NordicStorageRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageRenewalRater::baseRate(const NordicStorageRenewalInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_RENEWAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicStorageRenewalRater::validate(const NordicStorageRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicStorageRenewalRater::rateDiscountByClass(const NordicStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RENEWAL.DISCOUNTBYCLASS", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageRenewalRater::rateLoadingByClass(const NordicStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RENEWAL.LOADINGBYCLASS", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageRenewalRater::rateLevy(const NordicStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RENEWAL.LEVY", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageRenewalRater::rateExcessByRoute(const NordicStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RENEWAL.EXCESSBYROUTE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageRenewalRater::rateLevyForTerm(const NordicStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RENEWAL.LEVYFORTERM", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageRenewalRater::rateBrokerage(const NordicStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RENEWAL.BROKERAGE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageRenewalRater::rateBrokerageByAge(const NordicStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RENEWAL.BROKERAGEBYAGE", 1.25);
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

}  // namespace qnm::pricing
