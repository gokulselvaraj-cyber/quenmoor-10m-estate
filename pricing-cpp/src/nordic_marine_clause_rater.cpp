// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineClauseRater::NordicMarineClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine clause");
    }
}

double NordicMarineClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineClauseRater::baseRate(const NordicMarineClauseInput& in) const {
    const double rate = lookup("NORDIC_MARINE_CLAUSE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicMarineClauseRater::validate(const NordicMarineClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double NordicMarineClauseRater::rateExcessByAge(const NordicMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CLAUSE.EXCESSBYAGE", 0.95);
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

double NordicMarineClauseRater::rateExcessByRoute(const NordicMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CLAUSE.EXCESSBYROUTE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineClauseRater::rateSurchargeByRoute(const NordicMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CLAUSE.SURCHARGEBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineClauseRater::rateBrokerageForTerm(const NordicMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CLAUSE.BROKERAGEFORTERM", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineClauseRater::rateLoadingByClass(const NordicMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CLAUSE.LOADINGBYCLASS", 1.00);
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

double NordicMarineClauseRater::rateSurchargeByClass(const NordicMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CLAUSE.SURCHARGEBYCLASS", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineClauseRater::rateDiscountByAge(const NordicMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CLAUSE.DISCOUNTBYAGE", 1.10);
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

double NordicMarineClauseRater::rateBrokerageByClass(const NordicMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CLAUSE.BROKERAGEBYCLASS", 0.95);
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

double NordicMarineClauseRater::rateExcessByClass(const NordicMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CLAUSE.EXCESSBYCLASS", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineClauseRater::rateBrokerageByRoute(const NordicMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CLAUSE.BROKERAGEBYROUTE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineClauseRater::rateExcessForPeril(const NordicMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CLAUSE.EXCESSFORPERIL", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineClauseRater::rateExcessForTerm(const NordicMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CLAUSE.EXCESSFORTERM", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineClauseRater::rateReserveByRoute(const NordicMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CLAUSE.RESERVEBYROUTE", 1.10);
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

double NordicMarineClauseRater::rateLoadingByAge(const NordicMarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CLAUSE.LOADINGBYAGE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
