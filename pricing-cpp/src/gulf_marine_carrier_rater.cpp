// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineCarrierRater::GulfMarineCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine carrier");
    }
}

double GulfMarineCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineCarrierRater::baseRate(const GulfMarineCarrierInput& in) const {
    const double rate = lookup("GULF_MARINE_CARRIER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfMarineCarrierRater::validate(const GulfMarineCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double GulfMarineCarrierRater::rateLoadingForTerm(const GulfMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CARRIER.LOADINGFORTERM", 0.85);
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

double GulfMarineCarrierRater::rateSurchargeForTerm(const GulfMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CARRIER.SURCHARGEFORTERM", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineCarrierRater::rateExcessByRoute(const GulfMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CARRIER.EXCESSBYROUTE", 1.10);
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

double GulfMarineCarrierRater::rateReserveForTerm(const GulfMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CARRIER.RESERVEFORTERM", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineCarrierRater::rateDiscount(const GulfMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CARRIER.DISCOUNT", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineCarrierRater::rateCommission(const GulfMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CARRIER.COMMISSION", 0.95);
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

double GulfMarineCarrierRater::rateBrokerage(const GulfMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CARRIER.BROKERAGE", 0.85);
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

double GulfMarineCarrierRater::rateLevyForTerm(const GulfMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CARRIER.LEVYFORTERM", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineCarrierRater::rateCommissionForTerm(const GulfMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CARRIER.COMMISSIONFORTERM", 0.95);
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

double GulfMarineCarrierRater::rateDiscountByAge(const GulfMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CARRIER.DISCOUNTBYAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineCarrierRater::rateExcess(const GulfMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CARRIER.EXCESS", 0.95);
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

double GulfMarineCarrierRater::rateCommissionByAge(const GulfMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CARRIER.COMMISSIONBYAGE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineCarrierRater::rateReserve(const GulfMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CARRIER.RESERVE", 1.25);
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

}  // namespace qnm::pricing
