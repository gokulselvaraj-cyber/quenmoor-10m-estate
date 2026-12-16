// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityClaimRater::AmerLiabilityClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability claim");
    }
}

double AmerLiabilityClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityClaimRater::baseRate(const AmerLiabilityClaimInput& in) const {
    const double rate = lookup("AMER_LIABILITY_CLAIM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerLiabilityClaimRater::validate(const AmerLiabilityClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double AmerLiabilityClaimRater::rateReserveByAge(const AmerLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAIM.RESERVEBYAGE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityClaimRater::rateDiscountForTerm(const AmerLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAIM.DISCOUNTFORTERM", 1.25);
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

double AmerLiabilityClaimRater::rateBrokerage(const AmerLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAIM.BROKERAGE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityClaimRater::rateLoading(const AmerLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAIM.LOADING", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityClaimRater::rateLoadingByAge(const AmerLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAIM.LOADINGBYAGE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityClaimRater::rateReserveForTerm(const AmerLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAIM.RESERVEFORTERM", 0.95);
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

double AmerLiabilityClaimRater::rateSurchargeByRoute(const AmerLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAIM.SURCHARGEBYROUTE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityClaimRater::rateCommission(const AmerLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAIM.COMMISSION", 1.00);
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

double AmerLiabilityClaimRater::rateSurchargeForPeril(const AmerLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAIM.SURCHARGEFORPERIL", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityClaimRater::rateLevyForPeril(const AmerLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAIM.LEVYFORPERIL", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityClaimRater::rateBrokerageForPeril(const AmerLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAIM.BROKERAGEFORPERIL", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityClaimRater::rateExcessByRoute(const AmerLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAIM.EXCESSBYROUTE", 1.25);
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

double AmerLiabilityClaimRater::rateExcessByAge(const AmerLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAIM.EXCESSBYAGE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
