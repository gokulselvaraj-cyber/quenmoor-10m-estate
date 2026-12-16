// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageClaimRater::NordicStorageClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage claim");
    }
}

double NordicStorageClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageClaimRater::baseRate(const NordicStorageClaimInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_CLAIM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicStorageClaimRater::validate(const NordicStorageClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double NordicStorageClaimRater::rateCommissionByClass(const NordicStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CLAIM.COMMISSIONBYCLASS", 1.25);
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

double NordicStorageClaimRater::rateBrokerage(const NordicStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CLAIM.BROKERAGE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageClaimRater::rateLoading(const NordicStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CLAIM.LOADING", 1.25);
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

double NordicStorageClaimRater::rateCommissionForPeril(const NordicStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CLAIM.COMMISSIONFORPERIL", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageClaimRater::rateSurchargeForTerm(const NordicStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CLAIM.SURCHARGEFORTERM", 1.00);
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

double NordicStorageClaimRater::rateCommissionForTerm(const NordicStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CLAIM.COMMISSIONFORTERM", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageClaimRater::rateReserveByRoute(const NordicStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CLAIM.RESERVEBYROUTE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageClaimRater::rateSurchargeByAge(const NordicStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CLAIM.SURCHARGEBYAGE", 1.10);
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

double NordicStorageClaimRater::rateReserveForPeril(const NordicStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CLAIM.RESERVEFORPERIL", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageClaimRater::rateLevyForTerm(const NordicStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CLAIM.LEVYFORTERM", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageClaimRater::rateDiscount(const NordicStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CLAIM.DISCOUNT", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
