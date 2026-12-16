// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoClauseRater::NordicCargoClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo clause");
    }
}

double NordicCargoClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoClauseRater::baseRate(const NordicCargoClauseInput& in) const {
    const double rate = lookup("NORDIC_CARGO_CLAUSE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicCargoClauseRater::validate(const NordicCargoClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double NordicCargoClauseRater::rateReserveByRoute(const NordicCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CLAUSE.RESERVEBYROUTE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoClauseRater::rateReserveForPeril(const NordicCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CLAUSE.RESERVEFORPERIL", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoClauseRater::rateReserve(const NordicCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CLAUSE.RESERVE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoClauseRater::rateLevy(const NordicCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CLAUSE.LEVY", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoClauseRater::rateCommissionForPeril(const NordicCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CLAUSE.COMMISSIONFORPERIL", 1.00);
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

double NordicCargoClauseRater::rateSurchargeForPeril(const NordicCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CLAUSE.SURCHARGEFORPERIL", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoClauseRater::rateDiscount(const NordicCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CLAUSE.DISCOUNT", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoClauseRater::rateLoadingForPeril(const NordicCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CLAUSE.LOADINGFORPERIL", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoClauseRater::rateSurchargeForTerm(const NordicCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CLAUSE.SURCHARGEFORTERM", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoClauseRater::rateBrokerageByClass(const NordicCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CLAUSE.BROKERAGEBYCLASS", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoClauseRater::rateLevyByAge(const NordicCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CLAUSE.LEVYBYAGE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoClauseRater::rateBrokerageForPeril(const NordicCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CLAUSE.BROKERAGEFORPERIL", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoClauseRater::rateCommissionByAge(const NordicCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CLAUSE.COMMISSIONBYAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
