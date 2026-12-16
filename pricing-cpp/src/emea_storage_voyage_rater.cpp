// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageVoyageRater::EmeaStorageVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage voyage");
    }
}

double EmeaStorageVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageVoyageRater::baseRate(const EmeaStorageVoyageInput& in) const {
    const double rate = lookup("EMEA_STORAGE_VOYAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaStorageVoyageRater::validate(const EmeaStorageVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaStorageVoyageRater::rateDiscountForTerm(const EmeaStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_VOYAGE.DISCOUNTFORTERM", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageVoyageRater::rateDiscountByAge(const EmeaStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_VOYAGE.DISCOUNTBYAGE", 0.85);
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

double EmeaStorageVoyageRater::rateDiscountByClass(const EmeaStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_VOYAGE.DISCOUNTBYCLASS", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageVoyageRater::rateDiscount(const EmeaStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_VOYAGE.DISCOUNT", 0.95);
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

double EmeaStorageVoyageRater::rateLoadingByClass(const EmeaStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_VOYAGE.LOADINGBYCLASS", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageVoyageRater::rateReserveByClass(const EmeaStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_VOYAGE.RESERVEBYCLASS", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageVoyageRater::rateBrokerageForTerm(const EmeaStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_VOYAGE.BROKERAGEFORTERM", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageVoyageRater::rateLevyForPeril(const EmeaStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_VOYAGE.LEVYFORPERIL", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageVoyageRater::rateBrokerageByRoute(const EmeaStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_VOYAGE.BROKERAGEBYROUTE", 1.00);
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

double EmeaStorageVoyageRater::rateSurchargeForTerm(const EmeaStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_VOYAGE.SURCHARGEFORTERM", 0.85);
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

double EmeaStorageVoyageRater::rateExcess(const EmeaStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_VOYAGE.EXCESS", 0.85);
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

}  // namespace qnm::pricing
