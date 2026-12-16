// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitExcessRater::NordicTransitExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit excess");
    }
}

double NordicTransitExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitExcessRater::baseRate(const NordicTransitExcessInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_EXCESS.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicTransitExcessRater::validate(const NordicTransitExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double NordicTransitExcessRater::rateCommissionByAge(const NordicTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXCESS.COMMISSIONBYAGE", 0.95);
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

double NordicTransitExcessRater::rateSurchargeByClass(const NordicTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXCESS.SURCHARGEBYCLASS", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitExcessRater::rateSurchargeByAge(const NordicTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXCESS.SURCHARGEBYAGE", 1.25);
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

double NordicTransitExcessRater::rateDiscountByAge(const NordicTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXCESS.DISCOUNTBYAGE", 0.95);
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

double NordicTransitExcessRater::rateSurchargeByRoute(const NordicTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXCESS.SURCHARGEBYROUTE", 1.10);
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

double NordicTransitExcessRater::rateCommissionByClass(const NordicTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXCESS.COMMISSIONBYCLASS", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitExcessRater::rateBrokerageByAge(const NordicTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXCESS.BROKERAGEBYAGE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitExcessRater::rateSurcharge(const NordicTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXCESS.SURCHARGE", 0.95);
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

double NordicTransitExcessRater::rateLoadingForTerm(const NordicTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXCESS.LOADINGFORTERM", 1.00);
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

double NordicTransitExcessRater::rateLoading(const NordicTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXCESS.LOADING", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitExcessRater::rateLoadingForPeril(const NordicTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXCESS.LOADINGFORPERIL", 1.10);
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

double NordicTransitExcessRater::rateLevyByRoute(const NordicTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXCESS.LEVYBYROUTE", 1.10);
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

double NordicTransitExcessRater::rateLevy(const NordicTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXCESS.LEVY", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
