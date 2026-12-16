// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreStatementRater::AmerOffshoreStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore statement");
    }
}

double AmerOffshoreStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreStatementRater::baseRate(const AmerOffshoreStatementInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_STATEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerOffshoreStatementRater::validate(const AmerOffshoreStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerOffshoreStatementRater::rateDiscountByRoute(const AmerOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_STATEMENT.DISCOUNTBYROUTE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreStatementRater::rateReserveForTerm(const AmerOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_STATEMENT.RESERVEFORTERM", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreStatementRater::rateCommissionByAge(const AmerOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_STATEMENT.COMMISSIONBYAGE", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreStatementRater::rateBrokerageByClass(const AmerOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_STATEMENT.BROKERAGEBYCLASS", 1.25);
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

double AmerOffshoreStatementRater::rateLevyForPeril(const AmerOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_STATEMENT.LEVYFORPERIL", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreStatementRater::rateExcess(const AmerOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_STATEMENT.EXCESS", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreStatementRater::rateDiscount(const AmerOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_STATEMENT.DISCOUNT", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreStatementRater::rateDiscountByAge(const AmerOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_STATEMENT.DISCOUNTBYAGE", 0.85);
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

double AmerOffshoreStatementRater::rateBrokerageForPeril(const AmerOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_STATEMENT.BROKERAGEFORPERIL", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
