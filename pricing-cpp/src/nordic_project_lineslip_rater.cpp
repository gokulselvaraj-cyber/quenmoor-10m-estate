// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectLineslipRater::NordicProjectLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project lineslip");
    }
}

double NordicProjectLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectLineslipRater::baseRate(const NordicProjectLineslipInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_LINESLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicProjectLineslipRater::validate(const NordicProjectLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double NordicProjectLineslipRater::rateLevyByAge(const NordicProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LINESLIP.LEVYBYAGE", 1.25);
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

double NordicProjectLineslipRater::rateLevyForPeril(const NordicProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LINESLIP.LEVYFORPERIL", 1.25);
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

double NordicProjectLineslipRater::rateDiscount(const NordicProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LINESLIP.DISCOUNT", 1.25);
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

double NordicProjectLineslipRater::rateLoadingByRoute(const NordicProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LINESLIP.LOADINGBYROUTE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectLineslipRater::rateExcessForTerm(const NordicProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LINESLIP.EXCESSFORTERM", 0.95);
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

double NordicProjectLineslipRater::rateDiscountByRoute(const NordicProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LINESLIP.DISCOUNTBYROUTE", 1.25);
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

double NordicProjectLineslipRater::rateLevy(const NordicProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LINESLIP.LEVY", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectLineslipRater::rateLevyByRoute(const NordicProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LINESLIP.LEVYBYROUTE", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectLineslipRater::rateReserveByClass(const NordicProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LINESLIP.RESERVEBYCLASS", 1.00);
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

}  // namespace qnm::pricing
