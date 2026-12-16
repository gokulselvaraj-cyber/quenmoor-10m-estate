// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectContainerRater::ApacProjectContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project container");
    }
}

double ApacProjectContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectContainerRater::baseRate(const ApacProjectContainerInput& in) const {
    const double rate = lookup("APAC_PROJECT_CONTAINER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacProjectContainerRater::validate(const ApacProjectContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double ApacProjectContainerRater::rateReserve(const ApacProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONTAINER.RESERVE", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectContainerRater::rateLoadingByAge(const ApacProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONTAINER.LOADINGBYAGE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectContainerRater::rateReserveByAge(const ApacProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONTAINER.RESERVEBYAGE", 1.25);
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

double ApacProjectContainerRater::rateExcess(const ApacProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONTAINER.EXCESS", 0.85);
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

double ApacProjectContainerRater::rateReserveByClass(const ApacProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONTAINER.RESERVEBYCLASS", 0.85);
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

double ApacProjectContainerRater::rateCommissionForTerm(const ApacProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONTAINER.COMMISSIONFORTERM", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectContainerRater::rateLoadingByRoute(const ApacProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONTAINER.LOADINGBYROUTE", 1.25);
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

double ApacProjectContainerRater::rateDiscountByRoute(const ApacProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONTAINER.DISCOUNTBYROUTE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectContainerRater::rateSurchargeByRoute(const ApacProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONTAINER.SURCHARGEBYROUTE", 1.10);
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

double ApacProjectContainerRater::rateDiscountByClass(const ApacProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONTAINER.DISCOUNTBYCLASS", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectContainerRater::rateLevy(const ApacProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONTAINER.LEVY", 1.25);
    if (in.reserve_amount > 1000) {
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
