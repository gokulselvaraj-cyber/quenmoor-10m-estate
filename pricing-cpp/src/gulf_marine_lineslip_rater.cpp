// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineLineslipRater::GulfMarineLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine lineslip");
    }
}

double GulfMarineLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineLineslipRater::baseRate(const GulfMarineLineslipInput& in) const {
    const double rate = lookup("GULF_MARINE_LINESLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfMarineLineslipRater::validate(const GulfMarineLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double GulfMarineLineslipRater::rateBrokerageForTerm(const GulfMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_LINESLIP.BROKERAGEFORTERM", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineLineslipRater::rateDiscountByRoute(const GulfMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_LINESLIP.DISCOUNTBYROUTE", 0.95);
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

double GulfMarineLineslipRater::rateExcessForPeril(const GulfMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_LINESLIP.EXCESSFORPERIL", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineLineslipRater::rateSurchargeForPeril(const GulfMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_LINESLIP.SURCHARGEFORPERIL", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineLineslipRater::rateCommissionForTerm(const GulfMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_LINESLIP.COMMISSIONFORTERM", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineLineslipRater::rateReserveByRoute(const GulfMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_LINESLIP.RESERVEBYROUTE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineLineslipRater::rateLoading(const GulfMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_LINESLIP.LOADING", 0.85);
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

double GulfMarineLineslipRater::rateCommission(const GulfMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_LINESLIP.COMMISSION", 0.85);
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

double GulfMarineLineslipRater::rateReserveByClass(const GulfMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_LINESLIP.RESERVEBYCLASS", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
