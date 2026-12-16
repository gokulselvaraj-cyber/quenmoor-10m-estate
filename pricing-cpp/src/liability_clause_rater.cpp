// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityClauseRater::LiabilityClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability clause");
    }
}

double LiabilityClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityClauseRater::baseRate(const LiabilityClauseInput& in) const {
    const double rate = lookup("LIABILITY_CLAUSE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> LiabilityClauseRater::validate(const LiabilityClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double LiabilityClauseRater::rateExcessForPeril(const LiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAUSE.EXCESSFORPERIL", 0.85);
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

double LiabilityClauseRater::rateDiscountByAge(const LiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAUSE.DISCOUNTBYAGE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityClauseRater::rateBrokerageByRoute(const LiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAUSE.BROKERAGEBYROUTE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityClauseRater::rateExcessForTerm(const LiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAUSE.EXCESSFORTERM", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityClauseRater::rateSurcharge(const LiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAUSE.SURCHARGE", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityClauseRater::rateBrokerage(const LiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAUSE.BROKERAGE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityClauseRater::rateLoadingForPeril(const LiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAUSE.LOADINGFORPERIL", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityClauseRater::rateBrokerageForTerm(const LiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAUSE.BROKERAGEFORTERM", 0.95);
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

double LiabilityClauseRater::rateLevyByRoute(const LiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAUSE.LEVYBYROUTE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityClauseRater::rateCommissionForPeril(const LiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAUSE.COMMISSIONFORPERIL", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityClauseRater::rateLevyForTerm(const LiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAUSE.LEVYFORTERM", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityClauseRater::rateSurchargeByClass(const LiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CLAUSE.SURCHARGEBYCLASS", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
