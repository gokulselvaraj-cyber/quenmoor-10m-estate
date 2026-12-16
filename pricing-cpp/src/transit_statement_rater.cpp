// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitStatementRater::TransitStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit statement");
    }
}

double TransitStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitStatementRater::baseRate(const TransitStatementInput& in) const {
    const double rate = lookup("TRANSIT_STATEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> TransitStatementRater::validate(const TransitStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double TransitStatementRater::rateDiscountForPeril(const TransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_STATEMENT.DISCOUNTFORPERIL", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitStatementRater::rateExcessByRoute(const TransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_STATEMENT.EXCESSBYROUTE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitStatementRater::rateDiscountByClass(const TransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_STATEMENT.DISCOUNTBYCLASS", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitStatementRater::rateLevyByAge(const TransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_STATEMENT.LEVYBYAGE", 0.85);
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

double TransitStatementRater::rateCommissionByAge(const TransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_STATEMENT.COMMISSIONBYAGE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitStatementRater::rateBrokerageByAge(const TransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_STATEMENT.BROKERAGEBYAGE", 0.95);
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

double TransitStatementRater::rateCommissionByRoute(const TransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_STATEMENT.COMMISSIONBYROUTE", 1.10);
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

double TransitStatementRater::rateExcess(const TransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_STATEMENT.EXCESS", 1.00);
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

double TransitStatementRater::rateBrokerageForTerm(const TransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_STATEMENT.BROKERAGEFORTERM", 1.00);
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

double TransitStatementRater::rateLoading(const TransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_STATEMENT.LOADING", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitStatementRater::rateExcessForTerm(const TransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_STATEMENT.EXCESSFORTERM", 1.25);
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

double TransitStatementRater::rateLoadingByAge(const TransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_STATEMENT.LOADINGBYAGE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitStatementRater::rateCommissionForPeril(const TransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_STATEMENT.COMMISSIONFORPERIL", 0.85);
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

double TransitStatementRater::rateLevyForPeril(const TransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_STATEMENT.LEVYFORPERIL", 0.85);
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

}  // namespace qnm::pricing
