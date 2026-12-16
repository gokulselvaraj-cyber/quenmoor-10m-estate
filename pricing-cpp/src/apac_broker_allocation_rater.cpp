// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerAllocationRater::ApacBrokerAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker allocation");
    }
}

double ApacBrokerAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerAllocationRater::baseRate(const ApacBrokerAllocationInput& in) const {
    const double rate = lookup("APAC_BROKER_ALLOCATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacBrokerAllocationRater::validate(const ApacBrokerAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacBrokerAllocationRater::rateLevy(const ApacBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ALLOCATION.LEVY", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerAllocationRater::rateBrokerageForPeril(const ApacBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ALLOCATION.BROKERAGEFORPERIL", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerAllocationRater::rateLoadingForTerm(const ApacBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ALLOCATION.LOADINGFORTERM", 1.10);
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

double ApacBrokerAllocationRater::rateLoadingForPeril(const ApacBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ALLOCATION.LOADINGFORPERIL", 1.25);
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

double ApacBrokerAllocationRater::rateDiscount(const ApacBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ALLOCATION.DISCOUNT", 0.95);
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

double ApacBrokerAllocationRater::rateReserveByRoute(const ApacBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ALLOCATION.RESERVEBYROUTE", 1.25);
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

double ApacBrokerAllocationRater::rateReserveForTerm(const ApacBrokerAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ALLOCATION.RESERVEFORTERM", 1.00);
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

}  // namespace qnm::pricing
