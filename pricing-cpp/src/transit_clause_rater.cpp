// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitClauseRater::TransitClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit clause");
    }
}

double TransitClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitClauseRater::baseRate(const TransitClauseInput& in) const {
    const double rate = lookup("TRANSIT_CLAUSE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> TransitClauseRater::validate(const TransitClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double TransitClauseRater::rateExcessByAge(const TransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CLAUSE.EXCESSBYAGE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitClauseRater::rateLoadingByAge(const TransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CLAUSE.LOADINGBYAGE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitClauseRater::rateSurchargeForPeril(const TransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CLAUSE.SURCHARGEFORPERIL", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitClauseRater::rateLevyForTerm(const TransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CLAUSE.LEVYFORTERM", 1.00);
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

double TransitClauseRater::rateReserve(const TransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CLAUSE.RESERVE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitClauseRater::rateDiscountForTerm(const TransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CLAUSE.DISCOUNTFORTERM", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitClauseRater::rateExcessByClass(const TransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CLAUSE.EXCESSBYCLASS", 0.95);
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

double TransitClauseRater::rateDiscountByAge(const TransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CLAUSE.DISCOUNTBYAGE", 1.25);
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

double TransitClauseRater::rateReserveForPeril(const TransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CLAUSE.RESERVEFORPERIL", 1.25);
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
