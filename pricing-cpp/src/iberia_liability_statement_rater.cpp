// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityStatementRater::IberiaLiabilityStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability statement");
    }
}

double IberiaLiabilityStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityStatementRater::baseRate(const IberiaLiabilityStatementInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_STATEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaLiabilityStatementRater::validate(const IberiaLiabilityStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double IberiaLiabilityStatementRater::rateBrokerageForPeril(const IberiaLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_STATEMENT.BROKERAGEFORPERIL", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityStatementRater::rateSurcharge(const IberiaLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_STATEMENT.SURCHARGE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityStatementRater::rateLoadingForTerm(const IberiaLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_STATEMENT.LOADINGFORTERM", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityStatementRater::rateReserveByRoute(const IberiaLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_STATEMENT.RESERVEBYROUTE", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityStatementRater::rateDiscount(const IberiaLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_STATEMENT.DISCOUNT", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityStatementRater::rateBrokerageByRoute(const IberiaLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_STATEMENT.BROKERAGEBYROUTE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityStatementRater::rateReserveByAge(const IberiaLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_STATEMENT.RESERVEBYAGE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityStatementRater::rateBrokerageByClass(const IberiaLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_STATEMENT.BROKERAGEBYCLASS", 0.85);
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

double IberiaLiabilityStatementRater::rateCommission(const IberiaLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_STATEMENT.COMMISSION", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityStatementRater::rateLoadingForPeril(const IberiaLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_STATEMENT.LOADINGFORPERIL", 1.25);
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

double IberiaLiabilityStatementRater::rateReserve(const IberiaLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_STATEMENT.RESERVE", 1.10);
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

double IberiaLiabilityStatementRater::rateLevyByRoute(const IberiaLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_STATEMENT.LEVYBYROUTE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
