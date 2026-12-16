// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandClauseRater::IberiaInlandClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland clause");
    }
}

double IberiaInlandClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandClauseRater::baseRate(const IberiaInlandClauseInput& in) const {
    const double rate = lookup("IBERIA_INLAND_CLAUSE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaInlandClauseRater::validate(const IberiaInlandClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double IberiaInlandClauseRater::rateReserve(const IberiaInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAUSE.RESERVE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandClauseRater::rateBrokerageByAge(const IberiaInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAUSE.BROKERAGEBYAGE", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandClauseRater::rateLoadingForTerm(const IberiaInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAUSE.LOADINGFORTERM", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandClauseRater::rateCommissionByRoute(const IberiaInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAUSE.COMMISSIONBYROUTE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandClauseRater::rateReserveForPeril(const IberiaInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAUSE.RESERVEFORPERIL", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandClauseRater::rateLevyByClass(const IberiaInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAUSE.LEVYBYCLASS", 1.10);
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

double IberiaInlandClauseRater::rateLevyForTerm(const IberiaInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAUSE.LEVYFORTERM", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandClauseRater::rateSurchargeForTerm(const IberiaInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAUSE.SURCHARGEFORTERM", 1.10);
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

double IberiaInlandClauseRater::rateLevyByAge(const IberiaInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAUSE.LEVYBYAGE", 1.25);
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

double IberiaInlandClauseRater::rateExcessByAge(const IberiaInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAUSE.EXCESSBYAGE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandClauseRater::rateLevy(const IberiaInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAUSE.LEVY", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandClauseRater::rateCommissionForPeril(const IberiaInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAUSE.COMMISSIONFORPERIL", 1.25);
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

double IberiaInlandClauseRater::rateBrokerageForTerm(const IberiaInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAUSE.BROKERAGEFORTERM", 0.85);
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

double IberiaInlandClauseRater::rateExcessForPeril(const IberiaInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAUSE.EXCESSFORPERIL", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
