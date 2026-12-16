// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandClaimRater::AmerInlandClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland claim");
    }
}

double AmerInlandClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandClaimRater::baseRate(const AmerInlandClaimInput& in) const {
    const double rate = lookup("AMER_INLAND_CLAIM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerInlandClaimRater::validate(const AmerInlandClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double AmerInlandClaimRater::rateLevyByRoute(const AmerInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CLAIM.LEVYBYROUTE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandClaimRater::rateDiscountByClass(const AmerInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CLAIM.DISCOUNTBYCLASS", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandClaimRater::rateReserveByClass(const AmerInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CLAIM.RESERVEBYCLASS", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandClaimRater::rateReserve(const AmerInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CLAIM.RESERVE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandClaimRater::rateExcess(const AmerInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CLAIM.EXCESS", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandClaimRater::rateExcessForPeril(const AmerInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CLAIM.EXCESSFORPERIL", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandClaimRater::rateDiscountForTerm(const AmerInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CLAIM.DISCOUNTFORTERM", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandClaimRater::rateSurchargeByClass(const AmerInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CLAIM.SURCHARGEBYCLASS", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandClaimRater::rateExcessByRoute(const AmerInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CLAIM.EXCESSBYROUTE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandClaimRater::rateDiscountByRoute(const AmerInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CLAIM.DISCOUNTBYROUTE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandClaimRater::rateCommissionByClass(const AmerInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CLAIM.COMMISSIONBYCLASS", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandClaimRater::rateDiscountForPeril(const AmerInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CLAIM.DISCOUNTFORPERIL", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
