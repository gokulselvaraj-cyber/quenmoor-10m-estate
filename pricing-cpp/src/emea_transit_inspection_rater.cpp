// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitInspectionRater::EmeaTransitInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit inspection");
    }
}

double EmeaTransitInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitInspectionRater::baseRate(const EmeaTransitInspectionInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_INSPECTION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaTransitInspectionRater::validate(const EmeaTransitInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double EmeaTransitInspectionRater::rateExcessForPeril(const EmeaTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSPECTION.EXCESSFORPERIL", 0.85);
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

double EmeaTransitInspectionRater::rateBrokerage(const EmeaTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSPECTION.BROKERAGE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitInspectionRater::rateReserveForTerm(const EmeaTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSPECTION.RESERVEFORTERM", 1.00);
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

double EmeaTransitInspectionRater::rateReserveByRoute(const EmeaTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSPECTION.RESERVEBYROUTE", 0.95);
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

double EmeaTransitInspectionRater::rateDiscountForTerm(const EmeaTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSPECTION.DISCOUNTFORTERM", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
