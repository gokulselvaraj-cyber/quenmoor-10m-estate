// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetClauseRater::IberiaFleetClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet clause");
    }
}

double IberiaFleetClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetClauseRater::baseRate(const IberiaFleetClauseInput& in) const {
    const double rate = lookup("IBERIA_FLEET_CLAUSE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaFleetClauseRater::validate(const IberiaFleetClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double IberiaFleetClauseRater::rateCommissionForPeril(const IberiaFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CLAUSE.COMMISSIONFORPERIL", 0.95);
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

double IberiaFleetClauseRater::rateExcessByClass(const IberiaFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CLAUSE.EXCESSBYCLASS", 0.85);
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

double IberiaFleetClauseRater::rateSurchargeByRoute(const IberiaFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CLAUSE.SURCHARGEBYROUTE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetClauseRater::rateSurchargeForTerm(const IberiaFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CLAUSE.SURCHARGEFORTERM", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetClauseRater::rateBrokerageByRoute(const IberiaFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CLAUSE.BROKERAGEBYROUTE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetClauseRater::rateDiscountByClass(const IberiaFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CLAUSE.DISCOUNTBYCLASS", 1.10);
    if (in.deductible_amount > 1000) {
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
