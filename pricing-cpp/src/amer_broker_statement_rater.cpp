// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerStatementRater::AmerBrokerStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker statement");
    }
}

double AmerBrokerStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerStatementRater::baseRate(const AmerBrokerStatementInput& in) const {
    const double rate = lookup("AMER_BROKER_STATEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerBrokerStatementRater::validate(const AmerBrokerStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerBrokerStatementRater::rateSurchargeByRoute(const AmerBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_STATEMENT.SURCHARGEBYROUTE", 1.10);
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

double AmerBrokerStatementRater::rateExcessForPeril(const AmerBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_STATEMENT.EXCESSFORPERIL", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerStatementRater::rateCommissionByRoute(const AmerBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_STATEMENT.COMMISSIONBYROUTE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerStatementRater::rateReserveForTerm(const AmerBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_STATEMENT.RESERVEFORTERM", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerStatementRater::rateDiscount(const AmerBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_STATEMENT.DISCOUNT", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerStatementRater::rateBrokerageByAge(const AmerBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_STATEMENT.BROKERAGEBYAGE", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerStatementRater::rateLevyByAge(const AmerBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_STATEMENT.LEVYBYAGE", 1.00);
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

double AmerBrokerStatementRater::rateBrokerageByRoute(const AmerBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_STATEMENT.BROKERAGEBYROUTE", 1.25);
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

double AmerBrokerStatementRater::rateSurchargeForTerm(const AmerBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_STATEMENT.SURCHARGEFORTERM", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerStatementRater::rateReserveForPeril(const AmerBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_STATEMENT.RESERVEFORPERIL", 1.10);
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

}  // namespace qnm::pricing
