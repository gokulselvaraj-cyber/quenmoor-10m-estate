// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerStatementRater::IberiaBrokerStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker statement");
    }
}

double IberiaBrokerStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerStatementRater::baseRate(const IberiaBrokerStatementInput& in) const {
    const double rate = lookup("IBERIA_BROKER_STATEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaBrokerStatementRater::validate(const IberiaBrokerStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaBrokerStatementRater::rateSurchargeForTerm(const IberiaBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_STATEMENT.SURCHARGEFORTERM", 0.95);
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

double IberiaBrokerStatementRater::rateCommissionByAge(const IberiaBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_STATEMENT.COMMISSIONBYAGE", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerStatementRater::rateLoadingByAge(const IberiaBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_STATEMENT.LOADINGBYAGE", 1.25);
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

double IberiaBrokerStatementRater::rateDiscountByClass(const IberiaBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_STATEMENT.DISCOUNTBYCLASS", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerStatementRater::rateSurchargeByAge(const IberiaBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_STATEMENT.SURCHARGEBYAGE", 0.85);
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

double IberiaBrokerStatementRater::rateExcess(const IberiaBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_STATEMENT.EXCESS", 1.25);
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

double IberiaBrokerStatementRater::rateBrokerageByClass(const IberiaBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_STATEMENT.BROKERAGEBYCLASS", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerStatementRater::rateLoadingForTerm(const IberiaBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_STATEMENT.LOADINGFORTERM", 0.85);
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

double IberiaBrokerStatementRater::rateReserveForTerm(const IberiaBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_STATEMENT.RESERVEFORTERM", 0.95);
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

double IberiaBrokerStatementRater::rateCommissionByRoute(const IberiaBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_STATEMENT.COMMISSIONBYROUTE", 1.00);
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

}  // namespace qnm::pricing
