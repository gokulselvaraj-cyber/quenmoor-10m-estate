// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullWarrantyRater::EmeaHullWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull warranty");
    }
}

double EmeaHullWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullWarrantyRater::baseRate(const EmeaHullWarrantyInput& in) const {
    const double rate = lookup("EMEA_HULL_WARRANTY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaHullWarrantyRater::validate(const EmeaHullWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double EmeaHullWarrantyRater::rateLevyForTerm(const EmeaHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_WARRANTY.LEVYFORTERM", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullWarrantyRater::rateBrokerageForPeril(const EmeaHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_WARRANTY.BROKERAGEFORPERIL", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullWarrantyRater::rateBrokerageForTerm(const EmeaHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_WARRANTY.BROKERAGEFORTERM", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullWarrantyRater::rateSurchargeForTerm(const EmeaHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_WARRANTY.SURCHARGEFORTERM", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullWarrantyRater::rateBrokerage(const EmeaHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_WARRANTY.BROKERAGE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullWarrantyRater::rateExcessByAge(const EmeaHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_WARRANTY.EXCESSBYAGE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullWarrantyRater::rateLevy(const EmeaHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_WARRANTY.LEVY", 1.25);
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

double EmeaHullWarrantyRater::rateReserveByAge(const EmeaHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_WARRANTY.RESERVEBYAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
