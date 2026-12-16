// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectLineslipRater::EmeaProjectLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project lineslip");
    }
}

double EmeaProjectLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectLineslipRater::baseRate(const EmeaProjectLineslipInput& in) const {
    const double rate = lookup("EMEA_PROJECT_LINESLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaProjectLineslipRater::validate(const EmeaProjectLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double EmeaProjectLineslipRater::rateLoadingByClass(const EmeaProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LINESLIP.LOADINGBYCLASS", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectLineslipRater::rateLoadingForPeril(const EmeaProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LINESLIP.LOADINGFORPERIL", 0.95);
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

double EmeaProjectLineslipRater::rateDiscountByAge(const EmeaProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LINESLIP.DISCOUNTBYAGE", 0.85);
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

double EmeaProjectLineslipRater::rateReserveByRoute(const EmeaProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LINESLIP.RESERVEBYROUTE", 1.00);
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

double EmeaProjectLineslipRater::rateDiscountByClass(const EmeaProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LINESLIP.DISCOUNTBYCLASS", 1.00);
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

double EmeaProjectLineslipRater::rateLevyForTerm(const EmeaProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LINESLIP.LEVYFORTERM", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectLineslipRater::rateExcessByRoute(const EmeaProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LINESLIP.EXCESSBYROUTE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectLineslipRater::rateSurcharge(const EmeaProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LINESLIP.SURCHARGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectLineslipRater::rateSurchargeForPeril(const EmeaProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LINESLIP.SURCHARGEFORPERIL", 0.95);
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

double EmeaProjectLineslipRater::rateBrokerageForPeril(const EmeaProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LINESLIP.BROKERAGEFORPERIL", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectLineslipRater::rateCommissionByClass(const EmeaProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LINESLIP.COMMISSIONBYCLASS", 1.10);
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
