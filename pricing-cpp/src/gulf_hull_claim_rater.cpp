// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullClaimRater::GulfHullClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull claim");
    }
}

double GulfHullClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullClaimRater::baseRate(const GulfHullClaimInput& in) const {
    const double rate = lookup("GULF_HULL_CLAIM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfHullClaimRater::validate(const GulfHullClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double GulfHullClaimRater::rateExcessByClass(const GulfHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAIM.EXCESSBYCLASS", 0.85);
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

double GulfHullClaimRater::rateLevyByRoute(const GulfHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAIM.LEVYBYROUTE", 1.00);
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

double GulfHullClaimRater::rateLoadingForTerm(const GulfHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAIM.LOADINGFORTERM", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullClaimRater::rateCommissionForTerm(const GulfHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAIM.COMMISSIONFORTERM", 0.85);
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

double GulfHullClaimRater::rateBrokerageByAge(const GulfHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAIM.BROKERAGEBYAGE", 1.25);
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

double GulfHullClaimRater::rateDiscountByClass(const GulfHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAIM.DISCOUNTBYCLASS", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullClaimRater::rateSurchargeByClass(const GulfHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAIM.SURCHARGEBYCLASS", 0.95);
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

double GulfHullClaimRater::rateSurchargeForPeril(const GulfHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAIM.SURCHARGEFORPERIL", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullClaimRater::rateSurchargeByAge(const GulfHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAIM.SURCHARGEBYAGE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullClaimRater::rateExcessByRoute(const GulfHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAIM.EXCESSBYROUTE", 1.00);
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

double GulfHullClaimRater::rateBrokerageByClass(const GulfHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAIM.BROKERAGEBYCLASS", 1.10);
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

double GulfHullClaimRater::rateCommissionForPeril(const GulfHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAIM.COMMISSIONFORPERIL", 0.85);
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

double GulfHullClaimRater::rateSurcharge(const GulfHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAIM.SURCHARGE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
