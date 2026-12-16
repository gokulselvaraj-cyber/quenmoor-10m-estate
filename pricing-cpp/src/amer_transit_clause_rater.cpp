// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitClauseRater::AmerTransitClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit clause");
    }
}

double AmerTransitClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitClauseRater::baseRate(const AmerTransitClauseInput& in) const {
    const double rate = lookup("AMER_TRANSIT_CLAUSE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerTransitClauseRater::validate(const AmerTransitClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double AmerTransitClauseRater::rateBrokerageForTerm(const AmerTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CLAUSE.BROKERAGEFORTERM", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitClauseRater::rateLoadingForPeril(const AmerTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CLAUSE.LOADINGFORPERIL", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitClauseRater::rateDiscountForPeril(const AmerTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CLAUSE.DISCOUNTFORPERIL", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitClauseRater::rateSurchargeByRoute(const AmerTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CLAUSE.SURCHARGEBYROUTE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitClauseRater::rateBrokerageByClass(const AmerTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CLAUSE.BROKERAGEBYCLASS", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitClauseRater::rateExcessForPeril(const AmerTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CLAUSE.EXCESSFORPERIL", 1.10);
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

double AmerTransitClauseRater::rateReserveByClass(const AmerTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CLAUSE.RESERVEBYCLASS", 1.25);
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

double AmerTransitClauseRater::rateLoadingForTerm(const AmerTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CLAUSE.LOADINGFORTERM", 0.95);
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

double AmerTransitClauseRater::rateBrokerageByRoute(const AmerTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CLAUSE.BROKERAGEBYROUTE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitClauseRater::rateLevyByClass(const AmerTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CLAUSE.LEVYBYCLASS", 1.25);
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

double AmerTransitClauseRater::rateCommissionByClass(const AmerTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CLAUSE.COMMISSIONBYCLASS", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
