// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageInspectionRater::AmerStorageInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage inspection");
    }
}

double AmerStorageInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageInspectionRater::baseRate(const AmerStorageInspectionInput& in) const {
    const double rate = lookup("AMER_STORAGE_INSPECTION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerStorageInspectionRater::validate(const AmerStorageInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double AmerStorageInspectionRater::rateLevyByRoute(const AmerStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INSPECTION.LEVYBYROUTE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageInspectionRater::rateBrokerageByClass(const AmerStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INSPECTION.BROKERAGEBYCLASS", 0.95);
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

double AmerStorageInspectionRater::rateBrokerage(const AmerStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INSPECTION.BROKERAGE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageInspectionRater::rateLoadingForTerm(const AmerStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INSPECTION.LOADINGFORTERM", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageInspectionRater::rateSurchargeForPeril(const AmerStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INSPECTION.SURCHARGEFORPERIL", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageInspectionRater::rateReserveForPeril(const AmerStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INSPECTION.RESERVEFORPERIL", 1.25);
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

double AmerStorageInspectionRater::rateSurchargeForTerm(const AmerStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INSPECTION.SURCHARGEFORTERM", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageInspectionRater::rateReserveForTerm(const AmerStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INSPECTION.RESERVEFORTERM", 1.10);
    if (in.container_count > 1000) {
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
