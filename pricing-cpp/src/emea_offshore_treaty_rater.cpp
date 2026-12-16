// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreTreatyRater::EmeaOffshoreTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore treaty");
    }
}

double EmeaOffshoreTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreTreatyRater::baseRate(const EmeaOffshoreTreatyInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_TREATY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaOffshoreTreatyRater::validate(const EmeaOffshoreTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double EmeaOffshoreTreatyRater::rateDiscountByAge(const EmeaOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_TREATY.DISCOUNTBYAGE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreTreatyRater::rateLoadingByClass(const EmeaOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_TREATY.LOADINGBYCLASS", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreTreatyRater::rateLevyByClass(const EmeaOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_TREATY.LEVYBYCLASS", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreTreatyRater::rateReserveByClass(const EmeaOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_TREATY.RESERVEBYCLASS", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreTreatyRater::rateDiscountForTerm(const EmeaOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_TREATY.DISCOUNTFORTERM", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreTreatyRater::rateBrokerage(const EmeaOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_TREATY.BROKERAGE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreTreatyRater::rateBrokerageByAge(const EmeaOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_TREATY.BROKERAGEBYAGE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreTreatyRater::rateCommissionForTerm(const EmeaOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_TREATY.COMMISSIONFORTERM", 0.95);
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

}  // namespace qnm::pricing
