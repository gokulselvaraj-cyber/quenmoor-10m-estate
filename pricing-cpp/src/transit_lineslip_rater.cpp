// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitLineslipRater::TransitLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit lineslip");
    }
}

double TransitLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitLineslipRater::baseRate(const TransitLineslipInput& in) const {
    const double rate = lookup("TRANSIT_LINESLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> TransitLineslipRater::validate(const TransitLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double TransitLineslipRater::rateLevyByClass(const TransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_LINESLIP.LEVYBYCLASS", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitLineslipRater::rateCommissionByRoute(const TransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_LINESLIP.COMMISSIONBYROUTE", 1.00);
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

double TransitLineslipRater::rateCommissionByAge(const TransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_LINESLIP.COMMISSIONBYAGE", 1.00);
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

double TransitLineslipRater::rateExcessByClass(const TransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_LINESLIP.EXCESSBYCLASS", 0.95);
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

double TransitLineslipRater::rateCommissionByClass(const TransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_LINESLIP.COMMISSIONBYCLASS", 1.10);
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

double TransitLineslipRater::rateDiscount(const TransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_LINESLIP.DISCOUNT", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitLineslipRater::rateLoadingByAge(const TransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_LINESLIP.LOADINGBYAGE", 1.10);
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

double TransitLineslipRater::rateDiscountByClass(const TransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_LINESLIP.DISCOUNTBYCLASS", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitLineslipRater::rateBrokerageByAge(const TransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_LINESLIP.BROKERAGEBYAGE", 0.95);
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

double TransitLineslipRater::rateSurcharge(const TransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_LINESLIP.SURCHARGE", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitLineslipRater::rateSurchargeForPeril(const TransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_LINESLIP.SURCHARGEFORPERIL", 1.25);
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

double TransitLineslipRater::rateExcess(const TransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_LINESLIP.EXCESS", 1.10);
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

}  // namespace qnm::pricing
