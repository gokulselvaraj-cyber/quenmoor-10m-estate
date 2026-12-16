// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetCarrierRater::IberiaFleetCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet carrier");
    }
}

double IberiaFleetCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetCarrierRater::baseRate(const IberiaFleetCarrierInput& in) const {
    const double rate = lookup("IBERIA_FLEET_CARRIER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaFleetCarrierRater::validate(const IberiaFleetCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double IberiaFleetCarrierRater::rateSurchargeForTerm(const IberiaFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CARRIER.SURCHARGEFORTERM", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCarrierRater::rateDiscountByAge(const IberiaFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CARRIER.DISCOUNTBYAGE", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCarrierRater::rateExcess(const IberiaFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CARRIER.EXCESS", 1.25);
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

double IberiaFleetCarrierRater::rateExcessForTerm(const IberiaFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CARRIER.EXCESSFORTERM", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCarrierRater::rateLoadingByRoute(const IberiaFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CARRIER.LOADINGBYROUTE", 1.10);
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

double IberiaFleetCarrierRater::rateReserveByClass(const IberiaFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CARRIER.RESERVEBYCLASS", 1.25);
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

double IberiaFleetCarrierRater::rateReserveForTerm(const IberiaFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CARRIER.RESERVEFORTERM", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCarrierRater::rateExcessByRoute(const IberiaFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CARRIER.EXCESSBYROUTE", 1.10);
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

double IberiaFleetCarrierRater::rateReserveForPeril(const IberiaFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CARRIER.RESERVEFORPERIL", 0.95);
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

double IberiaFleetCarrierRater::rateLevyForTerm(const IberiaFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CARRIER.LEVYFORTERM", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCarrierRater::rateLoading(const IberiaFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CARRIER.LOADING", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
