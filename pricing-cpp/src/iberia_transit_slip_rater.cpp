// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitSlipRater::IberiaTransitSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit slip");
    }
}

double IberiaTransitSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitSlipRater::baseRate(const IberiaTransitSlipInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_SLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaTransitSlipRater::validate(const IberiaTransitSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double IberiaTransitSlipRater::rateDiscountByRoute(const IberiaTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SLIP.DISCOUNTBYROUTE", 1.00);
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

double IberiaTransitSlipRater::rateBrokerageForPeril(const IberiaTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SLIP.BROKERAGEFORPERIL", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitSlipRater::rateReserveForTerm(const IberiaTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SLIP.RESERVEFORTERM", 0.85);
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

double IberiaTransitSlipRater::rateExcessByRoute(const IberiaTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SLIP.EXCESSBYROUTE", 1.25);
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

double IberiaTransitSlipRater::rateExcess(const IberiaTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SLIP.EXCESS", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitSlipRater::rateBrokerageByRoute(const IberiaTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SLIP.BROKERAGEBYROUTE", 0.85);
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

double IberiaTransitSlipRater::rateReserveForPeril(const IberiaTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SLIP.RESERVEFORPERIL", 1.25);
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

double IberiaTransitSlipRater::rateLevyForPeril(const IberiaTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SLIP.LEVYFORPERIL", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
