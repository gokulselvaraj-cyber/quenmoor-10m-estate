// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineStatementRater::MarineStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine statement");
    }
}

double MarineStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineStatementRater::baseRate(const MarineStatementInput& in) const {
    const double rate = lookup("MARINE_STATEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> MarineStatementRater::validate(const MarineStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double MarineStatementRater::rateReserveForTerm(const MarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_STATEMENT.RESERVEFORTERM", 0.95);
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

double MarineStatementRater::rateReserve(const MarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_STATEMENT.RESERVE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineStatementRater::rateLevy(const MarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_STATEMENT.LEVY", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineStatementRater::rateLoadingByAge(const MarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_STATEMENT.LOADINGBYAGE", 0.95);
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

double MarineStatementRater::rateSurchargeByAge(const MarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_STATEMENT.SURCHARGEBYAGE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineStatementRater::rateBrokerageByAge(const MarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_STATEMENT.BROKERAGEBYAGE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineStatementRater::rateBrokerageByRoute(const MarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_STATEMENT.BROKERAGEBYROUTE", 1.10);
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

double MarineStatementRater::rateSurchargeForPeril(const MarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_STATEMENT.SURCHARGEFORPERIL", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineStatementRater::rateCommissionForTerm(const MarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_STATEMENT.COMMISSIONFORTERM", 1.25);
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

}  // namespace qnm::pricing
