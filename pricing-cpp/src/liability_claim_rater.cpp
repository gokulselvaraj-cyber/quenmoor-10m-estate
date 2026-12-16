// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityClaimRater::LiabilityClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability claim");
    }
}

double LiabilityClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityClaimRater::baseRate(const LiabilityClaimInput& in) const {
    const double rate = lookup("LIABILITY_CLAIM.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> LiabilityClaimRater::validate(const LiabilityClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double LiabilityClaimRater::rateBrokerageByAge(const LiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAIM.BROKERAGEBYAGE", 0.95);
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

double LiabilityClaimRater::rateCommissionByAge(const LiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAIM.COMMISSIONBYAGE", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityClaimRater::rateCommissionByRoute(const LiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAIM.COMMISSIONBYROUTE", 1.25);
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

double LiabilityClaimRater::rateSurchargeForTerm(const LiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAIM.SURCHARGEFORTERM", 0.85);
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

double LiabilityClaimRater::rateLoadingForTerm(const LiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAIM.LOADINGFORTERM", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityClaimRater::rateCommission(const LiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAIM.COMMISSION", 1.25);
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

double LiabilityClaimRater::rateSurchargeByAge(const LiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAIM.SURCHARGEBYAGE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityClaimRater::rateLevyForPeril(const LiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAIM.LEVYFORPERIL", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityClaimRater::rateBrokerageForTerm(const LiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAIM.BROKERAGEFORTERM", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityClaimRater::rateDiscountForTerm(const LiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAIM.DISCOUNTFORTERM", 1.25);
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

double LiabilityClaimRater::rateExcessByClass(const LiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAIM.EXCESSBYCLASS", 0.95);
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

double LiabilityClaimRater::rateLoadingByRoute(const LiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAIM.LOADINGBYROUTE", 1.25);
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

double LiabilityClaimRater::rateExcess(const LiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAIM.EXCESS", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
