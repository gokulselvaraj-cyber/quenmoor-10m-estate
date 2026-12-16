// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageClaimRater::EmeaStorageClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage claim");
    }
}

double EmeaStorageClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageClaimRater::baseRate(const EmeaStorageClaimInput& in) const {
    const double rate = lookup("EMEA_STORAGE_CLAIM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaStorageClaimRater::validate(const EmeaStorageClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double EmeaStorageClaimRater::rateLoading(const EmeaStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CLAIM.LOADING", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageClaimRater::rateLevy(const EmeaStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CLAIM.LEVY", 1.25);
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

double EmeaStorageClaimRater::rateCommissionByClass(const EmeaStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CLAIM.COMMISSIONBYCLASS", 1.25);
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

double EmeaStorageClaimRater::rateDiscountForTerm(const EmeaStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CLAIM.DISCOUNTFORTERM", 1.00);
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

double EmeaStorageClaimRater::rateExcessForPeril(const EmeaStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CLAIM.EXCESSFORPERIL", 0.95);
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

double EmeaStorageClaimRater::rateCommission(const EmeaStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CLAIM.COMMISSION", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageClaimRater::rateSurchargeForPeril(const EmeaStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CLAIM.SURCHARGEFORPERIL", 0.95);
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

double EmeaStorageClaimRater::rateExcessForTerm(const EmeaStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CLAIM.EXCESSFORTERM", 0.85);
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

}  // namespace qnm::pricing
