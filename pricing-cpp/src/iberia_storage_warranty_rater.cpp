// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageWarrantyRater::IberiaStorageWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage warranty");
    }
}

double IberiaStorageWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageWarrantyRater::baseRate(const IberiaStorageWarrantyInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_WARRANTY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaStorageWarrantyRater::validate(const IberiaStorageWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double IberiaStorageWarrantyRater::rateLevyForTerm(const IberiaStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_WARRANTY.LEVYFORTERM", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageWarrantyRater::rateCommission(const IberiaStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_WARRANTY.COMMISSION", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageWarrantyRater::rateExcessByAge(const IberiaStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_WARRANTY.EXCESSBYAGE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageWarrantyRater::rateExcessForTerm(const IberiaStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_WARRANTY.EXCESSFORTERM", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageWarrantyRater::rateLevyForPeril(const IberiaStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_WARRANTY.LEVYFORPERIL", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageWarrantyRater::rateSurchargeByClass(const IberiaStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_WARRANTY.SURCHARGEBYCLASS", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageWarrantyRater::rateReserveByAge(const IberiaStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_WARRANTY.RESERVEBYAGE", 1.00);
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

}  // namespace qnm::pricing
