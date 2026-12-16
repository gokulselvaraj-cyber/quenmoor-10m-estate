// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandClauseRater::NordicInlandClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland clause");
    }
}

double NordicInlandClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandClauseRater::baseRate(const NordicInlandClauseInput& in) const {
    const double rate = lookup("NORDIC_INLAND_CLAUSE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicInlandClauseRater::validate(const NordicInlandClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double NordicInlandClauseRater::rateBrokerageForTerm(const NordicInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CLAUSE.BROKERAGEFORTERM", 1.10);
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

double NordicInlandClauseRater::rateReserveForTerm(const NordicInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CLAUSE.RESERVEFORTERM", 1.00);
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

double NordicInlandClauseRater::rateLevyForPeril(const NordicInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CLAUSE.LEVYFORPERIL", 0.85);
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

double NordicInlandClauseRater::rateCommission(const NordicInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CLAUSE.COMMISSION", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandClauseRater::rateReserveForPeril(const NordicInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CLAUSE.RESERVEFORPERIL", 1.10);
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

double NordicInlandClauseRater::rateReserveByRoute(const NordicInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CLAUSE.RESERVEBYROUTE", 1.10);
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

double NordicInlandClauseRater::rateExcessForPeril(const NordicInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CLAUSE.EXCESSFORPERIL", 1.10);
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

double NordicInlandClauseRater::rateSurchargeByRoute(const NordicInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CLAUSE.SURCHARGEBYROUTE", 0.85);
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

double NordicInlandClauseRater::rateCommissionByClass(const NordicInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CLAUSE.COMMISSIONBYCLASS", 1.10);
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

double NordicInlandClauseRater::rateBrokerageByClass(const NordicInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CLAUSE.BROKERAGEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
