// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineClauseRater::EmeaMarineClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine clause");
    }
}

double EmeaMarineClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineClauseRater::baseRate(const EmeaMarineClauseInput& in) const {
    const double rate = lookup("EMEA_MARINE_CLAUSE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaMarineClauseRater::validate(const EmeaMarineClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaMarineClauseRater::rateSurchargeByAge(const EmeaMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CLAUSE.SURCHARGEBYAGE", 1.10);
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

double EmeaMarineClauseRater::rateBrokerageForTerm(const EmeaMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CLAUSE.BROKERAGEFORTERM", 1.25);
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

double EmeaMarineClauseRater::rateLoadingByClass(const EmeaMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CLAUSE.LOADINGBYCLASS", 1.25);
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

double EmeaMarineClauseRater::rateDiscount(const EmeaMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CLAUSE.DISCOUNT", 0.95);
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

double EmeaMarineClauseRater::rateExcessByClass(const EmeaMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CLAUSE.EXCESSBYCLASS", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineClauseRater::rateLoading(const EmeaMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CLAUSE.LOADING", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineClauseRater::rateReserveForTerm(const EmeaMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CLAUSE.RESERVEFORTERM", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineClauseRater::rateCommission(const EmeaMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CLAUSE.COMMISSION", 1.25);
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

double EmeaMarineClauseRater::rateExcessForTerm(const EmeaMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CLAUSE.EXCESSFORTERM", 1.25);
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

double EmeaMarineClauseRater::rateBrokerageByClass(const EmeaMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CLAUSE.BROKERAGEBYCLASS", 1.00);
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

double EmeaMarineClauseRater::rateExcess(const EmeaMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CLAUSE.EXCESS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineClauseRater::rateLevyForPeril(const EmeaMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CLAUSE.LEVYFORPERIL", 0.95);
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

double EmeaMarineClauseRater::rateLoadingByRoute(const EmeaMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CLAUSE.LOADINGBYROUTE", 1.25);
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

double EmeaMarineClauseRater::rateLevyByRoute(const EmeaMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CLAUSE.LEVYBYROUTE", 1.25);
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

}  // namespace qnm::pricing
