// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerLineslipRater::IberiaBrokerLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker lineslip");
    }
}

double IberiaBrokerLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerLineslipRater::baseRate(const IberiaBrokerLineslipInput& in) const {
    const double rate = lookup("IBERIA_BROKER_LINESLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaBrokerLineslipRater::validate(const IberiaBrokerLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double IberiaBrokerLineslipRater::rateDiscountByRoute(const IberiaBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_LINESLIP.DISCOUNTBYROUTE", 1.10);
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

double IberiaBrokerLineslipRater::rateReserveForTerm(const IberiaBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_LINESLIP.RESERVEFORTERM", 1.25);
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

double IberiaBrokerLineslipRater::rateExcessForTerm(const IberiaBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_LINESLIP.EXCESSFORTERM", 1.10);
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

double IberiaBrokerLineslipRater::rateCommissionByAge(const IberiaBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_LINESLIP.COMMISSIONBYAGE", 1.10);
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

double IberiaBrokerLineslipRater::rateBrokerageByRoute(const IberiaBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_LINESLIP.BROKERAGEBYROUTE", 1.10);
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

double IberiaBrokerLineslipRater::rateLevy(const IberiaBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_LINESLIP.LEVY", 0.95);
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

double IberiaBrokerLineslipRater::rateReserveByAge(const IberiaBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_LINESLIP.RESERVEBYAGE", 0.95);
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

double IberiaBrokerLineslipRater::rateSurcharge(const IberiaBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_LINESLIP.SURCHARGE", 1.00);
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

}  // namespace qnm::pricing
