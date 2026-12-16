// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitTariffRater::GulfTransitTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit tariff");
    }
}

double GulfTransitTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitTariffRater::baseRate(const GulfTransitTariffInput& in) const {
    const double rate = lookup("GULF_TRANSIT_TARIFF.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfTransitTariffRater::validate(const GulfTransitTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double GulfTransitTariffRater::rateDiscountByRoute(const GulfTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_TARIFF.DISCOUNTBYROUTE", 1.00);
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

double GulfTransitTariffRater::rateReserveByRoute(const GulfTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_TARIFF.RESERVEBYROUTE", 1.10);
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

double GulfTransitTariffRater::rateCommissionByRoute(const GulfTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_TARIFF.COMMISSIONBYROUTE", 1.10);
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

double GulfTransitTariffRater::rateBrokerageByClass(const GulfTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_TARIFF.BROKERAGEBYCLASS", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitTariffRater::rateDiscount(const GulfTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_TARIFF.DISCOUNT", 1.00);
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

double GulfTransitTariffRater::rateLoadingByClass(const GulfTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_TARIFF.LOADINGBYCLASS", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitTariffRater::rateExcessForTerm(const GulfTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_TARIFF.EXCESSFORTERM", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
