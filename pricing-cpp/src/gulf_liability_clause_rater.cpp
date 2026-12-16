// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilityClauseRater::GulfLiabilityClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability clause");
    }
}

double GulfLiabilityClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilityClauseRater::baseRate(const GulfLiabilityClauseInput& in) const {
    const double rate = lookup("GULF_LIABILITY_CLAUSE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfLiabilityClauseRater::validate(const GulfLiabilityClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double GulfLiabilityClauseRater::rateDiscount(const GulfLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CLAUSE.DISCOUNT", 1.10);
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

double GulfLiabilityClauseRater::rateBrokerageForTerm(const GulfLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CLAUSE.BROKERAGEFORTERM", 1.00);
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

double GulfLiabilityClauseRater::rateCommissionByAge(const GulfLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CLAUSE.COMMISSIONBYAGE", 1.25);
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

double GulfLiabilityClauseRater::rateReserveForPeril(const GulfLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CLAUSE.RESERVEFORPERIL", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityClauseRater::rateLevyByRoute(const GulfLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CLAUSE.LEVYBYROUTE", 0.85);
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

double GulfLiabilityClauseRater::rateReserveForTerm(const GulfLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CLAUSE.RESERVEFORTERM", 1.25);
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

double GulfLiabilityClauseRater::rateLoadingForTerm(const GulfLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CLAUSE.LOADINGFORTERM", 0.95);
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

double GulfLiabilityClauseRater::rateCommissionForPeril(const GulfLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CLAUSE.COMMISSIONFORPERIL", 1.25);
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

double GulfLiabilityClauseRater::rateSurchargeForPeril(const GulfLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CLAUSE.SURCHARGEFORPERIL", 1.25);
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

double GulfLiabilityClauseRater::rateDiscountByAge(const GulfLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CLAUSE.DISCOUNTBYAGE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityClauseRater::rateBrokerageByRoute(const GulfLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CLAUSE.BROKERAGEBYROUTE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityClauseRater::rateLevyForPeril(const GulfLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CLAUSE.LEVYFORPERIL", 1.10);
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

}  // namespace qnm::pricing
