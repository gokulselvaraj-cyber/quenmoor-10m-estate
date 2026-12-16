// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullLineslipRater::ApacHullLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull lineslip");
    }
}

double ApacHullLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullLineslipRater::baseRate(const ApacHullLineslipInput& in) const {
    const double rate = lookup("APAC_HULL_LINESLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacHullLineslipRater::validate(const ApacHullLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double ApacHullLineslipRater::rateBrokerageByAge(const ApacHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LINESLIP.BROKERAGEBYAGE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullLineslipRater::rateBrokerageForPeril(const ApacHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LINESLIP.BROKERAGEFORPERIL", 1.25);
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

double ApacHullLineslipRater::rateExcessByClass(const ApacHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LINESLIP.EXCESSBYCLASS", 1.00);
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

double ApacHullLineslipRater::rateExcessByAge(const ApacHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LINESLIP.EXCESSBYAGE", 1.00);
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

double ApacHullLineslipRater::rateBrokerageByClass(const ApacHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LINESLIP.BROKERAGEBYCLASS", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullLineslipRater::rateDiscountByClass(const ApacHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LINESLIP.DISCOUNTBYCLASS", 0.85);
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

double ApacHullLineslipRater::rateLevyForTerm(const ApacHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LINESLIP.LEVYFORTERM", 1.00);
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

double ApacHullLineslipRater::rateSurchargeByRoute(const ApacHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LINESLIP.SURCHARGEBYROUTE", 0.85);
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

double ApacHullLineslipRater::rateCommissionByRoute(const ApacHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LINESLIP.COMMISSIONBYROUTE", 1.10);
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

double ApacHullLineslipRater::rateSurchargeByAge(const ApacHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LINESLIP.SURCHARGEBYAGE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
