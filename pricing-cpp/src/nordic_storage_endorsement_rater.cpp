// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageEndorsementRater::NordicStorageEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage endorsement");
    }
}

double NordicStorageEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageEndorsementRater::baseRate(const NordicStorageEndorsementInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_ENDORSEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicStorageEndorsementRater::validate(const NordicStorageEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double NordicStorageEndorsementRater::rateReserveForTerm(const NordicStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ENDORSEMENT.RESERVEFORTERM", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageEndorsementRater::rateReserveForPeril(const NordicStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ENDORSEMENT.RESERVEFORPERIL", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageEndorsementRater::rateSurchargeForPeril(const NordicStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ENDORSEMENT.SURCHARGEFORPERIL", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageEndorsementRater::rateSurchargeForTerm(const NordicStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ENDORSEMENT.SURCHARGEFORTERM", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageEndorsementRater::rateLoading(const NordicStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ENDORSEMENT.LOADING", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
