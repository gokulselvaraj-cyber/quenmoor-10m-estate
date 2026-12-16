// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullEndorsementRater::GulfHullEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull endorsement");
    }
}

double GulfHullEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullEndorsementRater::baseRate(const GulfHullEndorsementInput& in) const {
    const double rate = lookup("GULF_HULL_ENDORSEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfHullEndorsementRater::validate(const GulfHullEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double GulfHullEndorsementRater::rateExcessByClass(const GulfHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ENDORSEMENT.EXCESSBYCLASS", 1.00);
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

double GulfHullEndorsementRater::rateLevyByRoute(const GulfHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ENDORSEMENT.LEVYBYROUTE", 0.95);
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

double GulfHullEndorsementRater::rateExcessForTerm(const GulfHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ENDORSEMENT.EXCESSFORTERM", 1.25);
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

double GulfHullEndorsementRater::rateLevyByAge(const GulfHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ENDORSEMENT.LEVYBYAGE", 0.85);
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

double GulfHullEndorsementRater::rateLoading(const GulfHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ENDORSEMENT.LOADING", 1.25);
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

double GulfHullEndorsementRater::rateBrokerageByRoute(const GulfHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ENDORSEMENT.BROKERAGEBYROUTE", 1.00);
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

double GulfHullEndorsementRater::rateCommission(const GulfHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ENDORSEMENT.COMMISSION", 1.25);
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

double GulfHullEndorsementRater::rateSurchargeByClass(const GulfHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ENDORSEMENT.SURCHARGEBYCLASS", 0.95);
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

double GulfHullEndorsementRater::rateExcess(const GulfHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ENDORSEMENT.EXCESS", 1.10);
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
