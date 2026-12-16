// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitLimitRater::EmeaTransitLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit limit");
    }
}

double EmeaTransitLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitLimitRater::baseRate(const EmeaTransitLimitInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_LIMIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaTransitLimitRater::validate(const EmeaTransitLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaTransitLimitRater::rateReserveByAge(const EmeaTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_LIMIT.RESERVEBYAGE", 0.85);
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

double EmeaTransitLimitRater::rateDiscountByAge(const EmeaTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_LIMIT.DISCOUNTBYAGE", 0.85);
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

double EmeaTransitLimitRater::rateLevyByAge(const EmeaTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_LIMIT.LEVYBYAGE", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitLimitRater::rateBrokerageByAge(const EmeaTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_LIMIT.BROKERAGEBYAGE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitLimitRater::rateBrokerage(const EmeaTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_LIMIT.BROKERAGE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitLimitRater::rateSurchargeForPeril(const EmeaTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_LIMIT.SURCHARGEFORPERIL", 0.95);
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

double EmeaTransitLimitRater::rateExcessByAge(const EmeaTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_LIMIT.EXCESSBYAGE", 0.85);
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

double EmeaTransitLimitRater::rateDiscountForTerm(const EmeaTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_LIMIT.DISCOUNTFORTERM", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitLimitRater::rateDiscount(const EmeaTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_LIMIT.DISCOUNT", 1.00);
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

double EmeaTransitLimitRater::rateSurchargeByAge(const EmeaTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_LIMIT.SURCHARGEBYAGE", 1.00);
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

double EmeaTransitLimitRater::rateCommissionForTerm(const EmeaTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_LIMIT.COMMISSIONFORTERM", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitLimitRater::rateCommission(const EmeaTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_LIMIT.COMMISSION", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitLimitRater::rateSurcharge(const EmeaTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_LIMIT.SURCHARGE", 1.00);
    if (in.net_amount > 1000) {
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
