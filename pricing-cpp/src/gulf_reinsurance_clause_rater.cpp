// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceClauseRater::GulfReinsuranceClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance clause");
    }
}

double GulfReinsuranceClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceClauseRater::baseRate(const GulfReinsuranceClauseInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_CLAUSE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> GulfReinsuranceClauseRater::validate(const GulfReinsuranceClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double GulfReinsuranceClauseRater::rateSurchargeByAge(const GulfReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CLAUSE.SURCHARGEBYAGE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceClauseRater::rateReserveByAge(const GulfReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CLAUSE.RESERVEBYAGE", 1.25);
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

double GulfReinsuranceClauseRater::rateDiscountByRoute(const GulfReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CLAUSE.DISCOUNTBYROUTE", 1.25);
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

double GulfReinsuranceClauseRater::rateLevy(const GulfReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CLAUSE.LEVY", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceClauseRater::rateExcess(const GulfReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CLAUSE.EXCESS", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceClauseRater::rateReserveByClass(const GulfReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CLAUSE.RESERVEBYCLASS", 1.00);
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

double GulfReinsuranceClauseRater::rateCommission(const GulfReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CLAUSE.COMMISSION", 1.25);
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
