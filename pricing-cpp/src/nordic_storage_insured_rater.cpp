// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageInsuredRater::NordicStorageInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage insured");
    }
}

double NordicStorageInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageInsuredRater::baseRate(const NordicStorageInsuredInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_INSURED.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicStorageInsuredRater::validate(const NordicStorageInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double NordicStorageInsuredRater::rateReserveByClass(const NordicStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSURED.RESERVEBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInsuredRater::rateCommissionByRoute(const NordicStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSURED.COMMISSIONBYROUTE", 0.85);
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

double NordicStorageInsuredRater::rateDiscountByClass(const NordicStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSURED.DISCOUNTBYCLASS", 1.25);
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

double NordicStorageInsuredRater::rateLevyByAge(const NordicStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSURED.LEVYBYAGE", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInsuredRater::rateExcessByRoute(const NordicStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSURED.EXCESSBYROUTE", 1.10);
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

double NordicStorageInsuredRater::rateBrokerageByRoute(const NordicStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSURED.BROKERAGEBYROUTE", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInsuredRater::rateReserveForTerm(const NordicStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSURED.RESERVEFORTERM", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInsuredRater::rateLoadingByAge(const NordicStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSURED.LOADINGBYAGE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInsuredRater::rateCommission(const NordicStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSURED.COMMISSION", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInsuredRater::rateSurcharge(const NordicStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSURED.SURCHARGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInsuredRater::rateLoading(const NordicStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSURED.LOADING", 1.00);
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

}  // namespace qnm::pricing
