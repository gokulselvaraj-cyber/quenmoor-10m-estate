// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitInsuredRater::EmeaTransitInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit insured");
    }
}

double EmeaTransitInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitInsuredRater::baseRate(const EmeaTransitInsuredInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_INSURED.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaTransitInsuredRater::validate(const EmeaTransitInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaTransitInsuredRater::rateCommissionForTerm(const EmeaTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSURED.COMMISSIONFORTERM", 1.00);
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

double EmeaTransitInsuredRater::rateLoading(const EmeaTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSURED.LOADING", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitInsuredRater::rateBrokerageByRoute(const EmeaTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSURED.BROKERAGEBYROUTE", 1.00);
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

double EmeaTransitInsuredRater::rateExcessByClass(const EmeaTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSURED.EXCESSBYCLASS", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitInsuredRater::rateDiscountByRoute(const EmeaTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSURED.DISCOUNTBYROUTE", 1.10);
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

double EmeaTransitInsuredRater::rateLoadingByClass(const EmeaTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSURED.LOADINGBYCLASS", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitInsuredRater::rateLoadingByRoute(const EmeaTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSURED.LOADINGBYROUTE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
