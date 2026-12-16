// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitCancellationRater::TransitCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit cancellation");
    }
}

double TransitCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitCancellationRater::baseRate(const TransitCancellationInput& in) const {
    const double rate = lookup("TRANSIT_CANCELLATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> TransitCancellationRater::validate(const TransitCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double TransitCancellationRater::rateSurcharge(const TransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CANCELLATION.SURCHARGE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCancellationRater::rateLevy(const TransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CANCELLATION.LEVY", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCancellationRater::rateLevyByAge(const TransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CANCELLATION.LEVYBYAGE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCancellationRater::rateReserveForPeril(const TransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CANCELLATION.RESERVEFORPERIL", 0.85);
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

double TransitCancellationRater::rateSurchargeByAge(const TransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CANCELLATION.SURCHARGEBYAGE", 0.95);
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

double TransitCancellationRater::rateBrokerageByClass(const TransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CANCELLATION.BROKERAGEBYCLASS", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCancellationRater::rateExcessByRoute(const TransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CANCELLATION.EXCESSBYROUTE", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCancellationRater::rateExcessByClass(const TransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CANCELLATION.EXCESSBYCLASS", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCancellationRater::rateReserveByClass(const TransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CANCELLATION.RESERVEBYCLASS", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCancellationRater::rateExcessForPeril(const TransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CANCELLATION.EXCESSFORPERIL", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCancellationRater::rateLevyByClass(const TransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CANCELLATION.LEVYBYCLASS", 0.85);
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

}  // namespace qnm::pricing
