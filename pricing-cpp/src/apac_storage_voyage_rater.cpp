// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageVoyageRater::ApacStorageVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage voyage");
    }
}

double ApacStorageVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageVoyageRater::baseRate(const ApacStorageVoyageInput& in) const {
    const double rate = lookup("APAC_STORAGE_VOYAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacStorageVoyageRater::validate(const ApacStorageVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double ApacStorageVoyageRater::rateSurchargeForTerm(const ApacStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_VOYAGE.SURCHARGEFORTERM", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageVoyageRater::rateReserveForPeril(const ApacStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_VOYAGE.RESERVEFORPERIL", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageVoyageRater::rateReserveForTerm(const ApacStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_VOYAGE.RESERVEFORTERM", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageVoyageRater::rateDiscountByRoute(const ApacStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_VOYAGE.DISCOUNTBYROUTE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageVoyageRater::rateBrokerageByAge(const ApacStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_VOYAGE.BROKERAGEBYAGE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageVoyageRater::rateLoadingByClass(const ApacStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_VOYAGE.LOADINGBYCLASS", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageVoyageRater::rateReserveByAge(const ApacStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_VOYAGE.RESERVEBYAGE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
