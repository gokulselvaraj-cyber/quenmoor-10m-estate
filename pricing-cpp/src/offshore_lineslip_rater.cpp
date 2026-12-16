// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreLineslipRater::OffshoreLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore lineslip");
    }
}

double OffshoreLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreLineslipRater::baseRate(const OffshoreLineslipInput& in) const {
    const double rate = lookup("OFFSHORE_LINESLIP.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> OffshoreLineslipRater::validate(const OffshoreLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double OffshoreLineslipRater::rateBrokerageForTerm(const OffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LINESLIP.BROKERAGEFORTERM", 0.85);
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

double OffshoreLineslipRater::rateLevyByRoute(const OffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LINESLIP.LEVYBYROUTE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreLineslipRater::rateSurcharge(const OffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LINESLIP.SURCHARGE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreLineslipRater::rateCommissionForPeril(const OffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LINESLIP.COMMISSIONFORPERIL", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreLineslipRater::rateReserveByClass(const OffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LINESLIP.RESERVEBYCLASS", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreLineslipRater::rateLevyForPeril(const OffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LINESLIP.LEVYFORPERIL", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreLineslipRater::rateExcessForPeril(const OffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LINESLIP.EXCESSFORPERIL", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreLineslipRater::rateReserve(const OffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LINESLIP.RESERVE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreLineslipRater::rateExcessForTerm(const OffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LINESLIP.EXCESSFORTERM", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreLineslipRater::rateDiscountForPeril(const OffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LINESLIP.DISCOUNTFORPERIL", 1.00);
    if (in.net_amount > 1000000) {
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
