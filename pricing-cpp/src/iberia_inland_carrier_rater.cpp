// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandCarrierRater::IberiaInlandCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland carrier");
    }
}

double IberiaInlandCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandCarrierRater::baseRate(const IberiaInlandCarrierInput& in) const {
    const double rate = lookup("IBERIA_INLAND_CARRIER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaInlandCarrierRater::validate(const IberiaInlandCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double IberiaInlandCarrierRater::rateReserveByClass(const IberiaInlandCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CARRIER.RESERVEBYCLASS", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCarrierRater::rateSurchargeByRoute(const IberiaInlandCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CARRIER.SURCHARGEBYROUTE", 0.85);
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

double IberiaInlandCarrierRater::rateLoadingByAge(const IberiaInlandCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CARRIER.LOADINGBYAGE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCarrierRater::rateExcessByAge(const IberiaInlandCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CARRIER.EXCESSBYAGE", 1.00);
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

double IberiaInlandCarrierRater::rateLoadingForPeril(const IberiaInlandCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CARRIER.LOADINGFORPERIL", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCarrierRater::rateBrokerageByAge(const IberiaInlandCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CARRIER.BROKERAGEBYAGE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCarrierRater::rateExcessForTerm(const IberiaInlandCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CARRIER.EXCESSFORTERM", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
