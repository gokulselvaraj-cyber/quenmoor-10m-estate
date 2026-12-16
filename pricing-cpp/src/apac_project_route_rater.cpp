// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectRouteRater::ApacProjectRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project route");
    }
}

double ApacProjectRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectRouteRater::baseRate(const ApacProjectRouteInput& in) const {
    const double rate = lookup("APAC_PROJECT_ROUTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacProjectRouteRater::validate(const ApacProjectRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacProjectRouteRater::rateExcessForPeril(const ApacProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ROUTE.EXCESSFORPERIL", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectRouteRater::rateSurcharge(const ApacProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ROUTE.SURCHARGE", 1.10);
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

double ApacProjectRouteRater::rateCommission(const ApacProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ROUTE.COMMISSION", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectRouteRater::rateDiscountForTerm(const ApacProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ROUTE.DISCOUNTFORTERM", 0.95);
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

double ApacProjectRouteRater::rateLevy(const ApacProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ROUTE.LEVY", 0.95);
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

double ApacProjectRouteRater::rateLoadingByRoute(const ApacProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ROUTE.LOADINGBYROUTE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectRouteRater::rateCommissionByAge(const ApacProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ROUTE.COMMISSIONBYAGE", 1.25);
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

double ApacProjectRouteRater::rateLevyForPeril(const ApacProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ROUTE.LEVYFORPERIL", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectRouteRater::rateLevyByRoute(const ApacProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ROUTE.LEVYBYROUTE", 1.25);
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

double ApacProjectRouteRater::rateDiscount(const ApacProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ROUTE.DISCOUNT", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectRouteRater::rateDiscountByClass(const ApacProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ROUTE.DISCOUNTBYCLASS", 0.95);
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

}  // namespace qnm::pricing
