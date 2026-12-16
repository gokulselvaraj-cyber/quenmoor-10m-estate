// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitRetrocessionRater::EmeaTransitRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit retrocession");
    }
}

double EmeaTransitRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitRetrocessionRater::baseRate(const EmeaTransitRetrocessionInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_RETROCESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaTransitRetrocessionRater::validate(const EmeaTransitRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double EmeaTransitRetrocessionRater::rateExcessForTerm(const EmeaTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RETROCESSION.EXCESSFORTERM", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitRetrocessionRater::rateDiscountByClass(const EmeaTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RETROCESSION.DISCOUNTBYCLASS", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitRetrocessionRater::rateSurcharge(const EmeaTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RETROCESSION.SURCHARGE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitRetrocessionRater::rateDiscountByRoute(const EmeaTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RETROCESSION.DISCOUNTBYROUTE", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitRetrocessionRater::rateCommissionForTerm(const EmeaTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RETROCESSION.COMMISSIONFORTERM", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
