// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoClauseRater::EmeaCargoClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo clause");
    }
}

double EmeaCargoClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoClauseRater::baseRate(const EmeaCargoClauseInput& in) const {
    const double rate = lookup("EMEA_CARGO_CLAUSE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaCargoClauseRater::validate(const EmeaCargoClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaCargoClauseRater::rateLoadingByRoute(const EmeaCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAUSE.LOADINGBYROUTE", 0.85);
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

double EmeaCargoClauseRater::rateLevy(const EmeaCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAUSE.LEVY", 1.00);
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

double EmeaCargoClauseRater::rateLoadingByClass(const EmeaCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAUSE.LOADINGBYCLASS", 0.95);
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

double EmeaCargoClauseRater::rateExcessForTerm(const EmeaCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAUSE.EXCESSFORTERM", 1.00);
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

double EmeaCargoClauseRater::rateLoadingByAge(const EmeaCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAUSE.LOADINGBYAGE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoClauseRater::rateLoadingForPeril(const EmeaCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAUSE.LOADINGFORPERIL", 1.10);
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

double EmeaCargoClauseRater::rateReserveForTerm(const EmeaCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAUSE.RESERVEFORTERM", 0.85);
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

double EmeaCargoClauseRater::rateSurchargeForTerm(const EmeaCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAUSE.SURCHARGEFORTERM", 1.25);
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

double EmeaCargoClauseRater::rateCommissionForPeril(const EmeaCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAUSE.COMMISSIONFORPERIL", 1.10);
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

double EmeaCargoClauseRater::rateCommissionByClass(const EmeaCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAUSE.COMMISSIONBYCLASS", 1.25);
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

double EmeaCargoClauseRater::rateLevyByAge(const EmeaCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAUSE.LEVYBYAGE", 0.85);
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

double EmeaCargoClauseRater::rateLoadingForTerm(const EmeaCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAUSE.LOADINGFORTERM", 1.25);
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

double EmeaCargoClauseRater::rateBrokerage(const EmeaCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAUSE.BROKERAGE", 0.85);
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

double EmeaCargoClauseRater::rateReserveByAge(const EmeaCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CLAUSE.RESERVEBYAGE", 1.10);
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

}  // namespace qnm::pricing
