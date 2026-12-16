// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullDepotRater::GulfHullDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull depot");
    }
}

double GulfHullDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullDepotRater::baseRate(const GulfHullDepotInput& in) const {
    const double rate = lookup("GULF_HULL_DEPOT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfHullDepotRater::validate(const GulfHullDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double GulfHullDepotRater::rateSurcharge(const GulfHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DEPOT.SURCHARGE", 1.00);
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

double GulfHullDepotRater::rateSurchargeForTerm(const GulfHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DEPOT.SURCHARGEFORTERM", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullDepotRater::rateLevyForTerm(const GulfHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DEPOT.LEVYFORTERM", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullDepotRater::rateExcessForPeril(const GulfHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DEPOT.EXCESSFORPERIL", 0.85);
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

double GulfHullDepotRater::rateDiscountForTerm(const GulfHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DEPOT.DISCOUNTFORTERM", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullDepotRater::rateBrokerage(const GulfHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DEPOT.BROKERAGE", 1.25);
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

double GulfHullDepotRater::rateLoadingForPeril(const GulfHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DEPOT.LOADINGFORPERIL", 0.85);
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

double GulfHullDepotRater::rateBrokerageByRoute(const GulfHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DEPOT.BROKERAGEBYROUTE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullDepotRater::rateSurchargeByAge(const GulfHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DEPOT.SURCHARGEBYAGE", 1.00);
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

}  // namespace qnm::pricing
