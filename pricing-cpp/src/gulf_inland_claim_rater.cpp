// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandClaimRater::GulfInlandClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland claim");
    }
}

double GulfInlandClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandClaimRater::baseRate(const GulfInlandClaimInput& in) const {
    const double rate = lookup("GULF_INLAND_CLAIM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfInlandClaimRater::validate(const GulfInlandClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double GulfInlandClaimRater::rateExcessForTerm(const GulfInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAIM.EXCESSFORTERM", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandClaimRater::rateCommissionByAge(const GulfInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAIM.COMMISSIONBYAGE", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandClaimRater::rateSurchargeByAge(const GulfInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAIM.SURCHARGEBYAGE", 1.00);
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

double GulfInlandClaimRater::rateCommissionForTerm(const GulfInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAIM.COMMISSIONFORTERM", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandClaimRater::rateExcess(const GulfInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAIM.EXCESS", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandClaimRater::rateDiscountByClass(const GulfInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAIM.DISCOUNTBYCLASS", 0.95);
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

double GulfInlandClaimRater::rateExcessByClass(const GulfInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAIM.EXCESSBYCLASS", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandClaimRater::rateDiscountByAge(const GulfInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAIM.DISCOUNTBYAGE", 0.85);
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

double GulfInlandClaimRater::rateBrokerageForPeril(const GulfInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAIM.BROKERAGEFORPERIL", 0.85);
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

double GulfInlandClaimRater::rateCommissionForPeril(const GulfInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAIM.COMMISSIONFORPERIL", 0.95);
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

double GulfInlandClaimRater::rateLevyByRoute(const GulfInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAIM.LEVYBYROUTE", 1.10);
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

double GulfInlandClaimRater::rateLoadingByRoute(const GulfInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAIM.LOADINGBYROUTE", 0.85);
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

double GulfInlandClaimRater::rateDiscountByRoute(const GulfInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAIM.DISCOUNTBYROUTE", 1.00);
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

double GulfInlandClaimRater::rateDiscountForTerm(const GulfInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CLAIM.DISCOUNTFORTERM", 1.00);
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
