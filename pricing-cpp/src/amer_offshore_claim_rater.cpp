// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreClaimRater::AmerOffshoreClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore claim");
    }
}

double AmerOffshoreClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreClaimRater::baseRate(const AmerOffshoreClaimInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_CLAIM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerOffshoreClaimRater::validate(const AmerOffshoreClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerOffshoreClaimRater::rateLevyForPeril(const AmerOffshoreClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAIM.LEVYFORPERIL", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreClaimRater::rateSurchargeByClass(const AmerOffshoreClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAIM.SURCHARGEBYCLASS", 0.95);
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

double AmerOffshoreClaimRater::rateBrokerageByAge(const AmerOffshoreClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAIM.BROKERAGEBYAGE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreClaimRater::rateCommissionForTerm(const AmerOffshoreClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAIM.COMMISSIONFORTERM", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreClaimRater::rateLevyForTerm(const AmerOffshoreClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAIM.LEVYFORTERM", 0.85);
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

double AmerOffshoreClaimRater::rateSurchargeByRoute(const AmerOffshoreClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAIM.SURCHARGEBYROUTE", 0.85);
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

double AmerOffshoreClaimRater::rateCommission(const AmerOffshoreClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAIM.COMMISSION", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreClaimRater::rateSurchargeByAge(const AmerOffshoreClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAIM.SURCHARGEBYAGE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreClaimRater::rateLoadingByClass(const AmerOffshoreClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAIM.LOADINGBYCLASS", 1.25);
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

double AmerOffshoreClaimRater::rateReserveForPeril(const AmerOffshoreClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAIM.RESERVEFORPERIL", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreClaimRater::rateCommissionByRoute(const AmerOffshoreClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAIM.COMMISSIONBYROUTE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreClaimRater::rateExcessByAge(const AmerOffshoreClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CLAIM.EXCESSBYAGE", 0.85);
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

}  // namespace qnm::pricing
