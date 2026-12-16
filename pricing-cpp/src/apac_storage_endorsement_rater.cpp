// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageEndorsementRater::ApacStorageEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage endorsement");
    }
}

double ApacStorageEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageEndorsementRater::baseRate(const ApacStorageEndorsementInput& in) const {
    const double rate = lookup("APAC_STORAGE_ENDORSEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacStorageEndorsementRater::validate(const ApacStorageEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ApacStorageEndorsementRater::rateDiscountForTerm(const ApacStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_ENDORSEMENT.DISCOUNTFORTERM", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageEndorsementRater::rateLoadingForTerm(const ApacStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_ENDORSEMENT.LOADINGFORTERM", 1.10);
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

double ApacStorageEndorsementRater::rateReserveByClass(const ApacStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_ENDORSEMENT.RESERVEBYCLASS", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageEndorsementRater::rateLevyByRoute(const ApacStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_ENDORSEMENT.LEVYBYROUTE", 0.85);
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

double ApacStorageEndorsementRater::rateDiscountForPeril(const ApacStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_ENDORSEMENT.DISCOUNTFORPERIL", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
