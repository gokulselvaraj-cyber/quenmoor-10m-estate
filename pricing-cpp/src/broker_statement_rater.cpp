// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerStatementRater::BrokerStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker statement");
    }
}

double BrokerStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerStatementRater::baseRate(const BrokerStatementInput& in) const {
    const double rate = lookup("BROKER_STATEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> BrokerStatementRater::validate(const BrokerStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double BrokerStatementRater::rateLevyByClass(const BrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_STATEMENT.LEVYBYCLASS", 1.25);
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

double BrokerStatementRater::rateCommission(const BrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_STATEMENT.COMMISSION", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerStatementRater::rateExcessForPeril(const BrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_STATEMENT.EXCESSFORPERIL", 1.10);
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

double BrokerStatementRater::rateLevy(const BrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_STATEMENT.LEVY", 1.25);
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

double BrokerStatementRater::rateExcessByRoute(const BrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_STATEMENT.EXCESSBYROUTE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerStatementRater::rateReserve(const BrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_STATEMENT.RESERVE", 1.10);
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

double BrokerStatementRater::rateBrokerageByRoute(const BrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_STATEMENT.BROKERAGEBYROUTE", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerStatementRater::rateBrokerageByAge(const BrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_STATEMENT.BROKERAGEBYAGE", 1.25);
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

double BrokerStatementRater::rateSurchargeByAge(const BrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_STATEMENT.SURCHARGEBYAGE", 1.00);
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

}  // namespace qnm::pricing
