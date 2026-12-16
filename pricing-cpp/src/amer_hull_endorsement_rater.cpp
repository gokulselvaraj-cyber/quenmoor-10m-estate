// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullEndorsementRater::AmerHullEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull endorsement");
    }
}

double AmerHullEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullEndorsementRater::baseRate(const AmerHullEndorsementInput& in) const {
    const double rate = lookup("AMER_HULL_ENDORSEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerHullEndorsementRater::validate(const AmerHullEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double AmerHullEndorsementRater::rateLoadingByRoute(const AmerHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ENDORSEMENT.LOADINGBYROUTE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullEndorsementRater::rateSurchargeByAge(const AmerHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ENDORSEMENT.SURCHARGEBYAGE", 1.10);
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

double AmerHullEndorsementRater::rateBrokerageForTerm(const AmerHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ENDORSEMENT.BROKERAGEFORTERM", 0.85);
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

double AmerHullEndorsementRater::rateBrokerageForPeril(const AmerHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ENDORSEMENT.BROKERAGEFORPERIL", 0.85);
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

double AmerHullEndorsementRater::rateSurchargeForTerm(const AmerHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ENDORSEMENT.SURCHARGEFORTERM", 0.95);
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

double AmerHullEndorsementRater::rateLoadingForPeril(const AmerHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ENDORSEMENT.LOADINGFORPERIL", 0.85);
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

}  // namespace qnm::pricing
