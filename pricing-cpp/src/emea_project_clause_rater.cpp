// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectClauseRater::EmeaProjectClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project clause");
    }
}

double EmeaProjectClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectClauseRater::baseRate(const EmeaProjectClauseInput& in) const {
    const double rate = lookup("EMEA_PROJECT_CLAUSE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaProjectClauseRater::validate(const EmeaProjectClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double EmeaProjectClauseRater::rateDiscountForPeril(const EmeaProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CLAUSE.DISCOUNTFORPERIL", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectClauseRater::rateLoadingForTerm(const EmeaProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CLAUSE.LOADINGFORTERM", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectClauseRater::rateReserve(const EmeaProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CLAUSE.RESERVE", 1.10);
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

double EmeaProjectClauseRater::rateBrokerageForTerm(const EmeaProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CLAUSE.BROKERAGEFORTERM", 0.85);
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

double EmeaProjectClauseRater::rateLevyByRoute(const EmeaProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CLAUSE.LEVYBYROUTE", 0.85);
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

double EmeaProjectClauseRater::rateLevyByClass(const EmeaProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CLAUSE.LEVYBYCLASS", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectClauseRater::rateSurchargeByRoute(const EmeaProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CLAUSE.SURCHARGEBYROUTE", 1.25);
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

double EmeaProjectClauseRater::rateSurchargeForPeril(const EmeaProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CLAUSE.SURCHARGEFORPERIL", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectClauseRater::rateSurchargeByAge(const EmeaProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CLAUSE.SURCHARGEBYAGE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectClauseRater::rateLoadingByClass(const EmeaProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CLAUSE.LOADINGBYCLASS", 1.10);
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

double EmeaProjectClauseRater::rateBrokerage(const EmeaProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CLAUSE.BROKERAGE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectClauseRater::rateExcessForPeril(const EmeaProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CLAUSE.EXCESSFORPERIL", 1.10);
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
