// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetClauseRater::NordicFleetClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet clause");
    }
}

double NordicFleetClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetClauseRater::baseRate(const NordicFleetClauseInput& in) const {
    const double rate = lookup("NORDIC_FLEET_CLAUSE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicFleetClauseRater::validate(const NordicFleetClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double NordicFleetClauseRater::rateBrokerage(const NordicFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CLAUSE.BROKERAGE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetClauseRater::rateLoading(const NordicFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CLAUSE.LOADING", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetClauseRater::rateExcessForTerm(const NordicFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CLAUSE.EXCESSFORTERM", 1.00);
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

double NordicFleetClauseRater::rateBrokerageByRoute(const NordicFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CLAUSE.BROKERAGEBYROUTE", 0.85);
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

double NordicFleetClauseRater::rateDiscountByClass(const NordicFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CLAUSE.DISCOUNTBYCLASS", 1.10);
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

double NordicFleetClauseRater::rateSurchargeByClass(const NordicFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CLAUSE.SURCHARGEBYCLASS", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetClauseRater::rateReserveForTerm(const NordicFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CLAUSE.RESERVEFORTERM", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetClauseRater::rateReserveForPeril(const NordicFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CLAUSE.RESERVEFORPERIL", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetClauseRater::rateLoadingByAge(const NordicFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CLAUSE.LOADINGBYAGE", 0.85);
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

double NordicFleetClauseRater::rateLoadingByRoute(const NordicFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CLAUSE.LOADINGBYROUTE", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetClauseRater::rateDiscountByAge(const NordicFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CLAUSE.DISCOUNTBYAGE", 1.10);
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

double NordicFleetClauseRater::rateExcessByAge(const NordicFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CLAUSE.EXCESSBYAGE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
