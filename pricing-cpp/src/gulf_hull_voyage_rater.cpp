// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullVoyageRater::GulfHullVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull voyage");
    }
}

double GulfHullVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullVoyageRater::baseRate(const GulfHullVoyageInput& in) const {
    const double rate = lookup("GULF_HULL_VOYAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfHullVoyageRater::validate(const GulfHullVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double GulfHullVoyageRater::rateSurchargeByAge(const GulfHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_VOYAGE.SURCHARGEBYAGE", 0.95);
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

double GulfHullVoyageRater::rateBrokerageForTerm(const GulfHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_VOYAGE.BROKERAGEFORTERM", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullVoyageRater::rateBrokerage(const GulfHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_VOYAGE.BROKERAGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullVoyageRater::rateExcessByAge(const GulfHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_VOYAGE.EXCESSBYAGE", 0.95);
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

double GulfHullVoyageRater::rateCommissionByClass(const GulfHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_VOYAGE.COMMISSIONBYCLASS", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullVoyageRater::rateLoading(const GulfHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_VOYAGE.LOADING", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullVoyageRater::rateReserveForPeril(const GulfHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_VOYAGE.RESERVEFORPERIL", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullVoyageRater::rateCommissionByAge(const GulfHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_VOYAGE.COMMISSIONBYAGE", 0.95);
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

double GulfHullVoyageRater::rateSurcharge(const GulfHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_VOYAGE.SURCHARGE", 1.00);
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

double GulfHullVoyageRater::rateExcessForTerm(const GulfHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_VOYAGE.EXCESSFORTERM", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullVoyageRater::rateExcessByClass(const GulfHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_VOYAGE.EXCESSBYCLASS", 1.10);
    if (in.line_count > 1000000) {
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
