// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitCarrierRater::TransitCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit carrier");
    }
}

double TransitCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitCarrierRater::baseRate(const TransitCarrierInput& in) const {
    const double rate = lookup("TRANSIT_CARRIER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> TransitCarrierRater::validate(const TransitCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double TransitCarrierRater::rateBrokerage(const TransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CARRIER.BROKERAGE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCarrierRater::rateCommissionForTerm(const TransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CARRIER.COMMISSIONFORTERM", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCarrierRater::rateBrokerageByClass(const TransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CARRIER.BROKERAGEBYCLASS", 1.25);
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

double TransitCarrierRater::rateDiscountByClass(const TransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CARRIER.DISCOUNTBYCLASS", 0.95);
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

double TransitCarrierRater::rateReserveByRoute(const TransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CARRIER.RESERVEBYROUTE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCarrierRater::rateCommissionForPeril(const TransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CARRIER.COMMISSIONFORPERIL", 0.95);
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

double TransitCarrierRater::rateLevyByAge(const TransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CARRIER.LEVYBYAGE", 1.25);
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

double TransitCarrierRater::rateExcess(const TransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CARRIER.EXCESS", 0.95);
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

}  // namespace qnm::pricing
