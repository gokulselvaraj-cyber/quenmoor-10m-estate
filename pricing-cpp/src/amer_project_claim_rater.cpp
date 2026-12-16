// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectClaimRater::AmerProjectClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project claim");
    }
}

double AmerProjectClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectClaimRater::baseRate(const AmerProjectClaimInput& in) const {
    const double rate = lookup("AMER_PROJECT_CLAIM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerProjectClaimRater::validate(const AmerProjectClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double AmerProjectClaimRater::rateExcessByRoute(const AmerProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CLAIM.EXCESSBYROUTE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectClaimRater::rateSurcharge(const AmerProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CLAIM.SURCHARGE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectClaimRater::rateSurchargeForPeril(const AmerProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CLAIM.SURCHARGEFORPERIL", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectClaimRater::rateLoadingByAge(const AmerProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CLAIM.LOADINGBYAGE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectClaimRater::rateLevyByRoute(const AmerProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CLAIM.LEVYBYROUTE", 1.00);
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

double AmerProjectClaimRater::rateExcessForPeril(const AmerProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CLAIM.EXCESSFORPERIL", 0.95);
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

double AmerProjectClaimRater::rateDiscountByClass(const AmerProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CLAIM.DISCOUNTBYCLASS", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectClaimRater::rateExcessByClass(const AmerProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CLAIM.EXCESSBYCLASS", 0.95);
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

double AmerProjectClaimRater::rateCommission(const AmerProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CLAIM.COMMISSION", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
