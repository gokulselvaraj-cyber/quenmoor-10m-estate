// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitStatementRater::NordicTransitStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit statement");
    }
}

double NordicTransitStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitStatementRater::baseRate(const NordicTransitStatementInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_STATEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicTransitStatementRater::validate(const NordicTransitStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double NordicTransitStatementRater::rateSurcharge(const NordicTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_STATEMENT.SURCHARGE", 0.85);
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

double NordicTransitStatementRater::rateBrokerageByRoute(const NordicTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_STATEMENT.BROKERAGEBYROUTE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitStatementRater::rateExcessForTerm(const NordicTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_STATEMENT.EXCESSFORTERM", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitStatementRater::rateLoadingForPeril(const NordicTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_STATEMENT.LOADINGFORPERIL", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitStatementRater::rateLoadingByClass(const NordicTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_STATEMENT.LOADINGBYCLASS", 1.10);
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

double NordicTransitStatementRater::rateLoadingForTerm(const NordicTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_STATEMENT.LOADINGFORTERM", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitStatementRater::rateBrokerageByClass(const NordicTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_STATEMENT.BROKERAGEBYCLASS", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitStatementRater::rateLevyByClass(const NordicTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_STATEMENT.LEVYBYCLASS", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitStatementRater::rateExcessByClass(const NordicTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_STATEMENT.EXCESSBYCLASS", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
