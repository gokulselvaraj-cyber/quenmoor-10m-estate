// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerAllocationRater::NordicBrokerAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker allocation");
    }
}

double NordicBrokerAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerAllocationRater::baseRate(const NordicBrokerAllocationInput& in) const {
    const double rate = lookup("NORDIC_BROKER_ALLOCATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicBrokerAllocationRater::validate(const NordicBrokerAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double NordicBrokerAllocationRater::rateBrokerageForTerm(const NordicBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ALLOCATION.BROKERAGEFORTERM", 0.85);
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

double NordicBrokerAllocationRater::rateCommissionByRoute(const NordicBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ALLOCATION.COMMISSIONBYROUTE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerAllocationRater::rateLevyByRoute(const NordicBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ALLOCATION.LEVYBYROUTE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerAllocationRater::rateReserveByAge(const NordicBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ALLOCATION.RESERVEBYAGE", 1.10);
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

double NordicBrokerAllocationRater::rateCommissionByClass(const NordicBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ALLOCATION.COMMISSIONBYCLASS", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerAllocationRater::rateLevy(const NordicBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ALLOCATION.LEVY", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerAllocationRater::rateLoadingForPeril(const NordicBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ALLOCATION.LOADINGFORPERIL", 0.95);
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

double NordicBrokerAllocationRater::rateLoading(const NordicBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ALLOCATION.LOADING", 0.95);
    if (in.sum_insured > 50000) {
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
