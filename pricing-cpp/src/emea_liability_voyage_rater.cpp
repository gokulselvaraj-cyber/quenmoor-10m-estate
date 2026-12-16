// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityVoyageRater::EmeaLiabilityVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability voyage");
    }
}

double EmeaLiabilityVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityVoyageRater::baseRate(const EmeaLiabilityVoyageInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_VOYAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaLiabilityVoyageRater::validate(const EmeaLiabilityVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaLiabilityVoyageRater::rateExcessByRoute(const EmeaLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_VOYAGE.EXCESSBYROUTE", 0.85);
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

double EmeaLiabilityVoyageRater::rateSurcharge(const EmeaLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_VOYAGE.SURCHARGE", 1.10);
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

double EmeaLiabilityVoyageRater::rateLevyForTerm(const EmeaLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_VOYAGE.LEVYFORTERM", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityVoyageRater::rateDiscount(const EmeaLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_VOYAGE.DISCOUNT", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityVoyageRater::rateLoadingByRoute(const EmeaLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_VOYAGE.LOADINGBYROUTE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
