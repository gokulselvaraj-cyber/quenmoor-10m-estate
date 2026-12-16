// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineClauseRater::AmerMarineClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine clause");
    }
}

double AmerMarineClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineClauseRater::baseRate(const AmerMarineClauseInput& in) const {
    const double rate = lookup("AMER_MARINE_CLAUSE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerMarineClauseRater::validate(const AmerMarineClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double AmerMarineClauseRater::rateSurchargeForTerm(const AmerMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CLAUSE.SURCHARGEFORTERM", 1.10);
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

double AmerMarineClauseRater::rateReserveForTerm(const AmerMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CLAUSE.RESERVEFORTERM", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineClauseRater::rateReserveByAge(const AmerMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CLAUSE.RESERVEBYAGE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineClauseRater::rateCommissionByRoute(const AmerMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CLAUSE.COMMISSIONBYROUTE", 0.85);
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

double AmerMarineClauseRater::rateSurcharge(const AmerMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CLAUSE.SURCHARGE", 1.10);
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

double AmerMarineClauseRater::rateExcessForPeril(const AmerMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CLAUSE.EXCESSFORPERIL", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineClauseRater::rateReserveByClass(const AmerMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CLAUSE.RESERVEBYCLASS", 1.10);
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

double AmerMarineClauseRater::rateLoadingForTerm(const AmerMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CLAUSE.LOADINGFORTERM", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineClauseRater::rateBrokerageByAge(const AmerMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CLAUSE.BROKERAGEBYAGE", 1.00);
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

}  // namespace qnm::pricing
