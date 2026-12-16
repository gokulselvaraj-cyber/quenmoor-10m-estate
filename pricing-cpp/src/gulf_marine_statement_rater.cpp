// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineStatementRater::GulfMarineStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine statement");
    }
}

double GulfMarineStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineStatementRater::baseRate(const GulfMarineStatementInput& in) const {
    const double rate = lookup("GULF_MARINE_STATEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfMarineStatementRater::validate(const GulfMarineStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double GulfMarineStatementRater::rateLoading(const GulfMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_STATEMENT.LOADING", 0.95);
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

double GulfMarineStatementRater::rateExcessByRoute(const GulfMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_STATEMENT.EXCESSBYROUTE", 0.95);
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

double GulfMarineStatementRater::rateExcessForTerm(const GulfMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_STATEMENT.EXCESSFORTERM", 1.10);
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

double GulfMarineStatementRater::rateSurchargeForPeril(const GulfMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_STATEMENT.SURCHARGEFORPERIL", 1.00);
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

double GulfMarineStatementRater::rateLoadingByRoute(const GulfMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_STATEMENT.LOADINGBYROUTE", 0.85);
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

double GulfMarineStatementRater::rateSurchargeByClass(const GulfMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_STATEMENT.SURCHARGEBYCLASS", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineStatementRater::rateReserveForPeril(const GulfMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_STATEMENT.RESERVEFORPERIL", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineStatementRater::rateExcess(const GulfMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_STATEMENT.EXCESS", 0.95);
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

double GulfMarineStatementRater::rateExcessByClass(const GulfMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_STATEMENT.EXCESSBYCLASS", 1.00);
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

double GulfMarineStatementRater::rateLevyForTerm(const GulfMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_STATEMENT.LEVYFORTERM", 0.95);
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

double GulfMarineStatementRater::rateBrokerageByClass(const GulfMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_STATEMENT.BROKERAGEBYCLASS", 0.95);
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

double GulfMarineStatementRater::rateLevyByRoute(const GulfMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_STATEMENT.LEVYBYROUTE", 0.85);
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

}  // namespace qnm::pricing
