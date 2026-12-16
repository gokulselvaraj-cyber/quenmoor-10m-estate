// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreLineslipRater::EmeaOffshoreLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore lineslip");
    }
}

double EmeaOffshoreLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreLineslipRater::baseRate(const EmeaOffshoreLineslipInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_LINESLIP.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaOffshoreLineslipRater::validate(const EmeaOffshoreLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double EmeaOffshoreLineslipRater::rateBrokerageForTerm(const EmeaOffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LINESLIP.BROKERAGEFORTERM", 0.95);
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

double EmeaOffshoreLineslipRater::rateSurchargeByRoute(const EmeaOffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LINESLIP.SURCHARGEBYROUTE", 1.00);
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

double EmeaOffshoreLineslipRater::rateReserveForPeril(const EmeaOffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LINESLIP.RESERVEFORPERIL", 1.00);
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

double EmeaOffshoreLineslipRater::rateDiscount(const EmeaOffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LINESLIP.DISCOUNT", 0.85);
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

double EmeaOffshoreLineslipRater::rateBrokerageByRoute(const EmeaOffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LINESLIP.BROKERAGEBYROUTE", 0.85);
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

}  // namespace qnm::pricing
