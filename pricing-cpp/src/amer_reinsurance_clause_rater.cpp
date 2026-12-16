// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceClauseRater::AmerReinsuranceClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance clause");
    }
}

double AmerReinsuranceClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceClauseRater::baseRate(const AmerReinsuranceClauseInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_CLAUSE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerReinsuranceClauseRater::validate(const AmerReinsuranceClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerReinsuranceClauseRater::rateLoadingByAge(const AmerReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CLAUSE.LOADINGBYAGE", 1.00);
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

double AmerReinsuranceClauseRater::rateLoadingByRoute(const AmerReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CLAUSE.LOADINGBYROUTE", 1.10);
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

double AmerReinsuranceClauseRater::rateLoading(const AmerReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CLAUSE.LOADING", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceClauseRater::rateDiscount(const AmerReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CLAUSE.DISCOUNT", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceClauseRater::rateLevyByClass(const AmerReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CLAUSE.LEVYBYCLASS", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceClauseRater::rateLoadingForTerm(const AmerReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CLAUSE.LOADINGFORTERM", 0.95);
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

double AmerReinsuranceClauseRater::rateCommissionByClass(const AmerReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CLAUSE.COMMISSIONBYCLASS", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceClauseRater::rateBrokerageByAge(const AmerReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CLAUSE.BROKERAGEBYAGE", 0.95);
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

double AmerReinsuranceClauseRater::rateExcessByClass(const AmerReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CLAUSE.EXCESSBYCLASS", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceClauseRater::rateCommissionForPeril(const AmerReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CLAUSE.COMMISSIONFORPERIL", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceClauseRater::rateDiscountByClass(const AmerReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CLAUSE.DISCOUNTBYCLASS", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceClauseRater::rateReserveByRoute(const AmerReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CLAUSE.RESERVEBYROUTE", 1.10);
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

double AmerReinsuranceClauseRater::rateExcessByRoute(const AmerReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CLAUSE.EXCESSBYROUTE", 1.00);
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

}  // namespace qnm::pricing
