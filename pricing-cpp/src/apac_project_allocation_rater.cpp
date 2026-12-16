// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectAllocationRater::ApacProjectAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project allocation");
    }
}

double ApacProjectAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectAllocationRater::baseRate(const ApacProjectAllocationInput& in) const {
    const double rate = lookup("APAC_PROJECT_ALLOCATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacProjectAllocationRater::validate(const ApacProjectAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double ApacProjectAllocationRater::rateCommissionByClass(const ApacProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ALLOCATION.COMMISSIONBYCLASS", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectAllocationRater::rateBrokerageForTerm(const ApacProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ALLOCATION.BROKERAGEFORTERM", 1.25);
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

double ApacProjectAllocationRater::rateLevyByClass(const ApacProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ALLOCATION.LEVYBYCLASS", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectAllocationRater::rateLevyByAge(const ApacProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ALLOCATION.LEVYBYAGE", 1.25);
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

double ApacProjectAllocationRater::rateExcessForTerm(const ApacProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ALLOCATION.EXCESSFORTERM", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectAllocationRater::rateDiscountByClass(const ApacProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ALLOCATION.DISCOUNTBYCLASS", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
