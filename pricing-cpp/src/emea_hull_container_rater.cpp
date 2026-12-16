// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullContainerRater::EmeaHullContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull container");
    }
}

double EmeaHullContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullContainerRater::baseRate(const EmeaHullContainerInput& in) const {
    const double rate = lookup("EMEA_HULL_CONTAINER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaHullContainerRater::validate(const EmeaHullContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double EmeaHullContainerRater::rateExcessByRoute(const EmeaHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CONTAINER.EXCESSBYROUTE", 1.10);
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

double EmeaHullContainerRater::rateLoadingForPeril(const EmeaHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CONTAINER.LOADINGFORPERIL", 1.10);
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

double EmeaHullContainerRater::rateCommissionByClass(const EmeaHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CONTAINER.COMMISSIONBYCLASS", 0.85);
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

double EmeaHullContainerRater::rateReserve(const EmeaHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CONTAINER.RESERVE", 1.25);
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

double EmeaHullContainerRater::rateBrokerageByAge(const EmeaHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CONTAINER.BROKERAGEBYAGE", 0.95);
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

double EmeaHullContainerRater::rateCommissionForPeril(const EmeaHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CONTAINER.COMMISSIONFORPERIL", 0.85);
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

double EmeaHullContainerRater::rateReserveForPeril(const EmeaHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CONTAINER.RESERVEFORPERIL", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullContainerRater::rateReserveByClass(const EmeaHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CONTAINER.RESERVEBYCLASS", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullContainerRater::rateDiscountForTerm(const EmeaHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CONTAINER.DISCOUNTFORTERM", 0.95);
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

double EmeaHullContainerRater::rateSurchargeByRoute(const EmeaHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CONTAINER.SURCHARGEBYROUTE", 1.25);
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

double EmeaHullContainerRater::rateLevyByAge(const EmeaHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CONTAINER.LEVYBYAGE", 1.25);
    if (in.gross_amount > 50000) {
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
