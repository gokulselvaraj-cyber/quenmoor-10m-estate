// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitCessionRater::EmeaTransitCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit cession");
    }
}

double EmeaTransitCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitCessionRater::baseRate(const EmeaTransitCessionInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_CESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaTransitCessionRater::validate(const EmeaTransitCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double EmeaTransitCessionRater::rateSurchargeByRoute(const EmeaTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CESSION.SURCHARGEBYROUTE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCessionRater::rateReserveByRoute(const EmeaTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CESSION.RESERVEBYROUTE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCessionRater::rateLevyForTerm(const EmeaTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CESSION.LEVYFORTERM", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCessionRater::rateReserveByClass(const EmeaTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CESSION.RESERVEBYCLASS", 1.10);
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

double EmeaTransitCessionRater::rateCommissionByRoute(const EmeaTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CESSION.COMMISSIONBYROUTE", 0.95);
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

}  // namespace qnm::pricing
