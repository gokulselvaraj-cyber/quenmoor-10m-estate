// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerStatementRater::NordicBrokerStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker statement");
    }
}

double NordicBrokerStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerStatementRater::baseRate(const NordicBrokerStatementInput& in) const {
    const double rate = lookup("NORDIC_BROKER_STATEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicBrokerStatementRater::validate(const NordicBrokerStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double NordicBrokerStatementRater::rateReserveByAge(const NordicBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_STATEMENT.RESERVEBYAGE", 1.00);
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

double NordicBrokerStatementRater::rateCommissionForTerm(const NordicBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_STATEMENT.COMMISSIONFORTERM", 1.25);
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

double NordicBrokerStatementRater::rateBrokerage(const NordicBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_STATEMENT.BROKERAGE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerStatementRater::rateReserveForPeril(const NordicBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_STATEMENT.RESERVEFORPERIL", 1.00);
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

double NordicBrokerStatementRater::rateExcessByAge(const NordicBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_STATEMENT.EXCESSBYAGE", 1.25);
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

double NordicBrokerStatementRater::rateLoadingByClass(const NordicBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_STATEMENT.LOADINGBYCLASS", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerStatementRater::rateLoadingForTerm(const NordicBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_STATEMENT.LOADINGFORTERM", 1.00);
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

double NordicBrokerStatementRater::rateExcess(const NordicBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_STATEMENT.EXCESS", 0.95);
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

double NordicBrokerStatementRater::rateBrokerageByAge(const NordicBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_STATEMENT.BROKERAGEBYAGE", 1.25);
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

double NordicBrokerStatementRater::rateCommissionByRoute(const NordicBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_STATEMENT.COMMISSIONBYROUTE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerStatementRater::rateLoadingByRoute(const NordicBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_STATEMENT.LOADINGBYROUTE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerStatementRater::rateReserveByRoute(const NordicBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_STATEMENT.RESERVEBYROUTE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerStatementRater::rateSurcharge(const NordicBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_STATEMENT.SURCHARGE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
