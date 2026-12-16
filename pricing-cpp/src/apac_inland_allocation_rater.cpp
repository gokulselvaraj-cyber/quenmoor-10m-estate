// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandAllocationRater::ApacInlandAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland allocation");
    }
}

double ApacInlandAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandAllocationRater::baseRate(const ApacInlandAllocationInput& in) const {
    const double rate = lookup("APAC_INLAND_ALLOCATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacInlandAllocationRater::validate(const ApacInlandAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double ApacInlandAllocationRater::rateBrokerageByClass(const ApacInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ALLOCATION.BROKERAGEBYCLASS", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandAllocationRater::rateExcessByClass(const ApacInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ALLOCATION.EXCESSBYCLASS", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandAllocationRater::rateLevyByRoute(const ApacInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ALLOCATION.LEVYBYROUTE", 0.85);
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

double ApacInlandAllocationRater::rateCommissionByClass(const ApacInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ALLOCATION.COMMISSIONBYCLASS", 1.00);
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

double ApacInlandAllocationRater::rateLevyForTerm(const ApacInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ALLOCATION.LEVYFORTERM", 1.10);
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

double ApacInlandAllocationRater::rateSurchargeByRoute(const ApacInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ALLOCATION.SURCHARGEBYROUTE", 1.10);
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

double ApacInlandAllocationRater::rateDiscountForTerm(const ApacInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ALLOCATION.DISCOUNTFORTERM", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
