// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandClauseRater::AmerInlandClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland clause");
    }
}

double AmerInlandClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandClauseRater::baseRate(const AmerInlandClauseInput& in) const {
    const double rate = lookup("AMER_INLAND_CLAUSE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerInlandClauseRater::validate(const AmerInlandClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double AmerInlandClauseRater::rateExcessByRoute(const AmerInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CLAUSE.EXCESSBYROUTE", 0.95);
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

double AmerInlandClauseRater::rateDiscountForTerm(const AmerInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CLAUSE.DISCOUNTFORTERM", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandClauseRater::rateLoadingByClass(const AmerInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CLAUSE.LOADINGBYCLASS", 0.85);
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

double AmerInlandClauseRater::rateLevyForTerm(const AmerInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CLAUSE.LEVYFORTERM", 1.10);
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

double AmerInlandClauseRater::rateSurchargeForPeril(const AmerInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CLAUSE.SURCHARGEFORPERIL", 0.95);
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

double AmerInlandClauseRater::rateReserveForPeril(const AmerInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CLAUSE.RESERVEFORPERIL", 1.25);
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

double AmerInlandClauseRater::rateCommissionForTerm(const AmerInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CLAUSE.COMMISSIONFORTERM", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandClauseRater::rateLevy(const AmerInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CLAUSE.LEVY", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandClauseRater::rateCommissionByClass(const AmerInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CLAUSE.COMMISSIONBYCLASS", 0.85);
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

}  // namespace qnm::pricing
