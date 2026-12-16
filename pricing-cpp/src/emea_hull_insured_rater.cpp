// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullInsuredRater::EmeaHullInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull insured");
    }
}

double EmeaHullInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullInsuredRater::baseRate(const EmeaHullInsuredInput& in) const {
    const double rate = lookup("EMEA_HULL_INSURED.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaHullInsuredRater::validate(const EmeaHullInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double EmeaHullInsuredRater::rateBrokerageForTerm(const EmeaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSURED.BROKERAGEFORTERM", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullInsuredRater::rateLoadingByClass(const EmeaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSURED.LOADINGBYCLASS", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullInsuredRater::rateBrokerage(const EmeaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSURED.BROKERAGE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullInsuredRater::rateSurchargeForTerm(const EmeaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSURED.SURCHARGEFORTERM", 0.95);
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

double EmeaHullInsuredRater::rateReserveByRoute(const EmeaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSURED.RESERVEBYROUTE", 0.95);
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

double EmeaHullInsuredRater::rateBrokerageByRoute(const EmeaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSURED.BROKERAGEBYROUTE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullInsuredRater::rateExcess(const EmeaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSURED.EXCESS", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullInsuredRater::rateReserveByAge(const EmeaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSURED.RESERVEBYAGE", 1.10);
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

double EmeaHullInsuredRater::rateBrokerageByClass(const EmeaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSURED.BROKERAGEBYCLASS", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullInsuredRater::rateSurchargeForPeril(const EmeaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSURED.SURCHARGEFORPERIL", 1.00);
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

double EmeaHullInsuredRater::rateSurcharge(const EmeaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSURED.SURCHARGE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
