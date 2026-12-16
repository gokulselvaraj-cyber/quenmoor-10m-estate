// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageSalvageRater::ApacStorageSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage salvage");
    }
}

double ApacStorageSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageSalvageRater::baseRate(const ApacStorageSalvageInput& in) const {
    const double rate = lookup("APAC_STORAGE_SALVAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacStorageSalvageRater::validate(const ApacStorageSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacStorageSalvageRater::rateExcess(const ApacStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SALVAGE.EXCESS", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageSalvageRater::rateLoadingForPeril(const ApacStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SALVAGE.LOADINGFORPERIL", 0.95);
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

double ApacStorageSalvageRater::rateSurchargeForTerm(const ApacStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SALVAGE.SURCHARGEFORTERM", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageSalvageRater::rateCommission(const ApacStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SALVAGE.COMMISSION", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageSalvageRater::rateReserveByClass(const ApacStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SALVAGE.RESERVEBYCLASS", 1.00);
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

}  // namespace qnm::pricing
