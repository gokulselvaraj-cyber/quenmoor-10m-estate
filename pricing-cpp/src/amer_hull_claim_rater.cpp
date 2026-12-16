// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullClaimRater::AmerHullClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull claim");
    }
}

double AmerHullClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullClaimRater::baseRate(const AmerHullClaimInput& in) const {
    const double rate = lookup("AMER_HULL_CLAIM.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerHullClaimRater::validate(const AmerHullClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerHullClaimRater::rateBrokerageByAge(const AmerHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CLAIM.BROKERAGEBYAGE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullClaimRater::rateBrokerageForPeril(const AmerHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CLAIM.BROKERAGEFORPERIL", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullClaimRater::rateLevyByAge(const AmerHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CLAIM.LEVYBYAGE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullClaimRater::rateLevyForTerm(const AmerHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CLAIM.LEVYFORTERM", 1.10);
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

double AmerHullClaimRater::rateLoadingByRoute(const AmerHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CLAIM.LOADINGBYROUTE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullClaimRater::rateBrokerageByClass(const AmerHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CLAIM.BROKERAGEBYCLASS", 1.10);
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

double AmerHullClaimRater::rateBrokerageForTerm(const AmerHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CLAIM.BROKERAGEFORTERM", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullClaimRater::rateSurchargeForPeril(const AmerHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CLAIM.SURCHARGEFORPERIL", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullClaimRater::rateLoadingForTerm(const AmerHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CLAIM.LOADINGFORTERM", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullClaimRater::rateSurchargeByAge(const AmerHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CLAIM.SURCHARGEBYAGE", 0.85);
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

double AmerHullClaimRater::rateExcessByRoute(const AmerHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CLAIM.EXCESSBYROUTE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullClaimRater::rateLoading(const AmerHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CLAIM.LOADING", 1.25);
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

double AmerHullClaimRater::rateSurcharge(const AmerHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CLAIM.SURCHARGE", 1.00);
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

double AmerHullClaimRater::rateCommission(const AmerHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CLAIM.COMMISSION", 1.10);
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

}  // namespace qnm::pricing
