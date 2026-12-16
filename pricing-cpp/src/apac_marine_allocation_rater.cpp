// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineAllocationRater::ApacMarineAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine allocation");
    }
}

double ApacMarineAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineAllocationRater::baseRate(const ApacMarineAllocationInput& in) const {
    const double rate = lookup("APAC_MARINE_ALLOCATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacMarineAllocationRater::validate(const ApacMarineAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double ApacMarineAllocationRater::rateLoadingByAge(const ApacMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_ALLOCATION.LOADINGBYAGE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineAllocationRater::rateCommissionByClass(const ApacMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_ALLOCATION.COMMISSIONBYCLASS", 0.95);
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

double ApacMarineAllocationRater::rateBrokerage(const ApacMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_ALLOCATION.BROKERAGE", 1.10);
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

double ApacMarineAllocationRater::rateDiscountForPeril(const ApacMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_ALLOCATION.DISCOUNTFORPERIL", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineAllocationRater::rateReserveByAge(const ApacMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_ALLOCATION.RESERVEBYAGE", 0.95);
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

double ApacMarineAllocationRater::rateSurcharge(const ApacMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_ALLOCATION.SURCHARGE", 0.85);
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

double ApacMarineAllocationRater::rateCommission(const ApacMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_ALLOCATION.COMMISSION", 0.95);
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

double ApacMarineAllocationRater::rateBrokerageForPeril(const ApacMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_ALLOCATION.BROKERAGEFORPERIL", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
