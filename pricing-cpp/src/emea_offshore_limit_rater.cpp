// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreLimitRater::EmeaOffshoreLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore limit");
    }
}

double EmeaOffshoreLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreLimitRater::baseRate(const EmeaOffshoreLimitInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_LIMIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaOffshoreLimitRater::validate(const EmeaOffshoreLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double EmeaOffshoreLimitRater::rateCommissionByRoute(const EmeaOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LIMIT.COMMISSIONBYROUTE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreLimitRater::rateExcessByClass(const EmeaOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LIMIT.EXCESSBYCLASS", 1.25);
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

double EmeaOffshoreLimitRater::rateDiscountForPeril(const EmeaOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LIMIT.DISCOUNTFORPERIL", 0.85);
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

double EmeaOffshoreLimitRater::rateDiscountByRoute(const EmeaOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LIMIT.DISCOUNTBYROUTE", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreLimitRater::rateDiscountForTerm(const EmeaOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LIMIT.DISCOUNTFORTERM", 1.10);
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

double EmeaOffshoreLimitRater::rateSurchargeForPeril(const EmeaOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LIMIT.SURCHARGEFORPERIL", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreLimitRater::rateBrokerageByRoute(const EmeaOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LIMIT.BROKERAGEBYROUTE", 0.85);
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

double EmeaOffshoreLimitRater::rateBrokerageForTerm(const EmeaOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LIMIT.BROKERAGEFORTERM", 1.25);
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

double EmeaOffshoreLimitRater::rateBrokerageByClass(const EmeaOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LIMIT.BROKERAGEBYCLASS", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreLimitRater::rateReserveForPeril(const EmeaOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LIMIT.RESERVEFORPERIL", 0.85);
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

double EmeaOffshoreLimitRater::rateBrokerage(const EmeaOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LIMIT.BROKERAGE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
