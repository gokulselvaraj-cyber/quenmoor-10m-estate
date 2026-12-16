// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitRateRater::NordicTransitRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit rate");
    }
}

double NordicTransitRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitRateRater::baseRate(const NordicTransitRateInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_RATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicTransitRateRater::validate(const NordicTransitRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double NordicTransitRateRater::rateReserveByRoute(const NordicTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RATE.RESERVEBYROUTE", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitRateRater::rateSurchargeByClass(const NordicTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RATE.SURCHARGEBYCLASS", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitRateRater::rateReserveByClass(const NordicTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RATE.RESERVEBYCLASS", 1.00);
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

double NordicTransitRateRater::rateLoading(const NordicTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RATE.LOADING", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitRateRater::rateBrokerageByClass(const NordicTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RATE.BROKERAGEBYCLASS", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitRateRater::rateDiscountForTerm(const NordicTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RATE.DISCOUNTFORTERM", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
