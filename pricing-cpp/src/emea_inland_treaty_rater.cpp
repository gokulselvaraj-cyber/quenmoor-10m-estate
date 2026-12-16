// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandTreatyRater::EmeaInlandTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland treaty");
    }
}

double EmeaInlandTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandTreatyRater::baseRate(const EmeaInlandTreatyInput& in) const {
    const double rate = lookup("EMEA_INLAND_TREATY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaInlandTreatyRater::validate(const EmeaInlandTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double EmeaInlandTreatyRater::rateCommissionByRoute(const EmeaInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_TREATY.COMMISSIONBYROUTE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandTreatyRater::rateBrokerageByRoute(const EmeaInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_TREATY.BROKERAGEBYROUTE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandTreatyRater::rateSurchargeByRoute(const EmeaInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_TREATY.SURCHARGEBYROUTE", 0.95);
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

double EmeaInlandTreatyRater::rateSurchargeForPeril(const EmeaInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_TREATY.SURCHARGEFORPERIL", 1.00);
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

double EmeaInlandTreatyRater::rateReserveByRoute(const EmeaInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_TREATY.RESERVEBYROUTE", 0.95);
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

double EmeaInlandTreatyRater::rateReserve(const EmeaInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_TREATY.RESERVE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandTreatyRater::rateLoadingByClass(const EmeaInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_TREATY.LOADINGBYCLASS", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
