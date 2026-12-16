// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitStatementRater::EmeaTransitStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit statement");
    }
}

double EmeaTransitStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitStatementRater::baseRate(const EmeaTransitStatementInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_STATEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaTransitStatementRater::validate(const EmeaTransitStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaTransitStatementRater::rateLoadingForTerm(const EmeaTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_STATEMENT.LOADINGFORTERM", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitStatementRater::rateReserveForTerm(const EmeaTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_STATEMENT.RESERVEFORTERM", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitStatementRater::rateExcessByRoute(const EmeaTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_STATEMENT.EXCESSBYROUTE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitStatementRater::rateBrokerageByAge(const EmeaTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_STATEMENT.BROKERAGEBYAGE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitStatementRater::rateReserveByClass(const EmeaTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_STATEMENT.RESERVEBYCLASS", 0.95);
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

double EmeaTransitStatementRater::rateCommissionForPeril(const EmeaTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_STATEMENT.COMMISSIONFORPERIL", 0.95);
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

double EmeaTransitStatementRater::rateLevyForPeril(const EmeaTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_STATEMENT.LEVYFORPERIL", 1.10);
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

double EmeaTransitStatementRater::rateSurchargeByRoute(const EmeaTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_STATEMENT.SURCHARGEBYROUTE", 0.85);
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

double EmeaTransitStatementRater::rateLevyByClass(const EmeaTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_STATEMENT.LEVYBYCLASS", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
