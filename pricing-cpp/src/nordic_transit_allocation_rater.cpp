// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitAllocationRater::NordicTransitAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit allocation");
    }
}

double NordicTransitAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitAllocationRater::baseRate(const NordicTransitAllocationInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_ALLOCATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicTransitAllocationRater::validate(const NordicTransitAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double NordicTransitAllocationRater::rateDiscountForTerm(const NordicTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ALLOCATION.DISCOUNTFORTERM", 1.00);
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

double NordicTransitAllocationRater::rateSurchargeForTerm(const NordicTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ALLOCATION.SURCHARGEFORTERM", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitAllocationRater::rateBrokerageForPeril(const NordicTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ALLOCATION.BROKERAGEFORPERIL", 1.25);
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

double NordicTransitAllocationRater::rateLoadingForPeril(const NordicTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ALLOCATION.LOADINGFORPERIL", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitAllocationRater::rateReserveForPeril(const NordicTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ALLOCATION.RESERVEFORPERIL", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitAllocationRater::rateCommissionByClass(const NordicTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ALLOCATION.COMMISSIONBYCLASS", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitAllocationRater::rateLoadingByRoute(const NordicTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ALLOCATION.LOADINGBYROUTE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitAllocationRater::rateCommissionForTerm(const NordicTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ALLOCATION.COMMISSIONFORTERM", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
