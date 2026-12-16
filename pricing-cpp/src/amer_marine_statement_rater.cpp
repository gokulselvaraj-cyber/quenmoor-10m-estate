// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineStatementRater::AmerMarineStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine statement");
    }
}

double AmerMarineStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineStatementRater::baseRate(const AmerMarineStatementInput& in) const {
    const double rate = lookup("AMER_MARINE_STATEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerMarineStatementRater::validate(const AmerMarineStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double AmerMarineStatementRater::rateCommissionByRoute(const AmerMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_STATEMENT.COMMISSIONBYROUTE", 1.10);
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

double AmerMarineStatementRater::rateDiscountForTerm(const AmerMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_STATEMENT.DISCOUNTFORTERM", 1.10);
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

double AmerMarineStatementRater::rateLoadingForPeril(const AmerMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_STATEMENT.LOADINGFORPERIL", 1.25);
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

double AmerMarineStatementRater::rateBrokerageByClass(const AmerMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_STATEMENT.BROKERAGEBYCLASS", 0.95);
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

double AmerMarineStatementRater::rateLevy(const AmerMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_STATEMENT.LEVY", 1.00);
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

double AmerMarineStatementRater::rateDiscountByAge(const AmerMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_STATEMENT.DISCOUNTBYAGE", 0.95);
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

double AmerMarineStatementRater::rateCommissionForTerm(const AmerMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_STATEMENT.COMMISSIONFORTERM", 1.25);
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

double AmerMarineStatementRater::rateSurchargeByAge(const AmerMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_STATEMENT.SURCHARGEBYAGE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineStatementRater::rateExcessByAge(const AmerMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_STATEMENT.EXCESSBYAGE", 1.25);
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
