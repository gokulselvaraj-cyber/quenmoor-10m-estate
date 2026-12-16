// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageInspectionRater::EmeaStorageInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage inspection");
    }
}

double EmeaStorageInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageInspectionRater::baseRate(const EmeaStorageInspectionInput& in) const {
    const double rate = lookup("EMEA_STORAGE_INSPECTION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaStorageInspectionRater::validate(const EmeaStorageInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double EmeaStorageInspectionRater::rateLevyByClass(const EmeaStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INSPECTION.LEVYBYCLASS", 1.25);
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

double EmeaStorageInspectionRater::rateSurcharge(const EmeaStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INSPECTION.SURCHARGE", 0.95);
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

double EmeaStorageInspectionRater::rateBrokerageForTerm(const EmeaStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INSPECTION.BROKERAGEFORTERM", 1.00);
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

double EmeaStorageInspectionRater::rateSurchargeForPeril(const EmeaStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INSPECTION.SURCHARGEFORPERIL", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageInspectionRater::rateLevy(const EmeaStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INSPECTION.LEVY", 0.85);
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

double EmeaStorageInspectionRater::rateLoadingByAge(const EmeaStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INSPECTION.LOADINGBYAGE", 1.25);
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

}  // namespace qnm::pricing
