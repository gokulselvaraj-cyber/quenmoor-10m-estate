// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitAccumulationRater::EmeaTransitAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit accumulation");
    }
}

double EmeaTransitAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitAccumulationRater::baseRate(const EmeaTransitAccumulationInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_ACCUMULATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaTransitAccumulationRater::validate(const EmeaTransitAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double EmeaTransitAccumulationRater::rateExcessByRoute(const EmeaTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ACCUMULATION.EXCESSBYROUTE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitAccumulationRater::rateSurchargeByRoute(const EmeaTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ACCUMULATION.SURCHARGEBYROUTE", 1.10);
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

double EmeaTransitAccumulationRater::rateLoadingByAge(const EmeaTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ACCUMULATION.LOADINGBYAGE", 0.95);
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

double EmeaTransitAccumulationRater::rateBrokerageByRoute(const EmeaTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ACCUMULATION.BROKERAGEBYROUTE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitAccumulationRater::rateDiscount(const EmeaTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ACCUMULATION.DISCOUNT", 1.25);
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

double EmeaTransitAccumulationRater::rateExcessByAge(const EmeaTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ACCUMULATION.EXCESSBYAGE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitAccumulationRater::rateCommissionForPeril(const EmeaTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ACCUMULATION.COMMISSIONFORPERIL", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitAccumulationRater::rateLevyByClass(const EmeaTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ACCUMULATION.LEVYBYCLASS", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
