// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerStatementRater::EmeaBrokerStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker statement");
    }
}

double EmeaBrokerStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerStatementRater::baseRate(const EmeaBrokerStatementInput& in) const {
    const double rate = lookup("EMEA_BROKER_STATEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaBrokerStatementRater::validate(const EmeaBrokerStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double EmeaBrokerStatementRater::rateReserveForTerm(const EmeaBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_STATEMENT.RESERVEFORTERM", 1.25);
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

double EmeaBrokerStatementRater::rateExcessByAge(const EmeaBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_STATEMENT.EXCESSBYAGE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerStatementRater::rateExcessForTerm(const EmeaBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_STATEMENT.EXCESSFORTERM", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerStatementRater::rateLevyByClass(const EmeaBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_STATEMENT.LEVYBYCLASS", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerStatementRater::rateReserveForPeril(const EmeaBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_STATEMENT.RESERVEFORPERIL", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerStatementRater::rateSurchargeForPeril(const EmeaBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_STATEMENT.SURCHARGEFORPERIL", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerStatementRater::rateReserve(const EmeaBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_STATEMENT.RESERVE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerStatementRater::rateLevyForPeril(const EmeaBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_STATEMENT.LEVYFORPERIL", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerStatementRater::rateSurchargeByClass(const EmeaBrokerStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_STATEMENT.SURCHARGEBYCLASS", 1.25);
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

}  // namespace qnm::pricing
