// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoClaimRater::EmeaCargoClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo claim");
    }
}

double EmeaCargoClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoClaimRater::baseRate(const EmeaCargoClaimInput& in) const {
    const double rate = lookup("EMEA_CARGO_CLAIM.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaCargoClaimRater::validate(const EmeaCargoClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double EmeaCargoClaimRater::rateCommissionByClass(const EmeaCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAIM.COMMISSIONBYCLASS", 1.10);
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

double EmeaCargoClaimRater::rateReserveForTerm(const EmeaCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAIM.RESERVEFORTERM", 1.00);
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

double EmeaCargoClaimRater::rateExcessForPeril(const EmeaCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAIM.EXCESSFORPERIL", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoClaimRater::rateCommissionForPeril(const EmeaCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAIM.COMMISSIONFORPERIL", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoClaimRater::rateReserveForPeril(const EmeaCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAIM.RESERVEFORPERIL", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoClaimRater::rateDiscountByAge(const EmeaCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAIM.DISCOUNTBYAGE", 1.00);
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

double EmeaCargoClaimRater::rateExcessForTerm(const EmeaCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAIM.EXCESSFORTERM", 1.00);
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

double EmeaCargoClaimRater::rateBrokerageByAge(const EmeaCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAIM.BROKERAGEBYAGE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoClaimRater::rateDiscount(const EmeaCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAIM.DISCOUNT", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoClaimRater::rateSurchargeByAge(const EmeaCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAIM.SURCHARGEBYAGE", 1.25);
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

double EmeaCargoClaimRater::rateLoadingForTerm(const EmeaCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAIM.LOADINGFORTERM", 1.10);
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

double EmeaCargoClaimRater::rateDiscountForTerm(const EmeaCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAIM.DISCOUNTFORTERM", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoClaimRater::rateSurchargeForPeril(const EmeaCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAIM.SURCHARGEFORPERIL", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
