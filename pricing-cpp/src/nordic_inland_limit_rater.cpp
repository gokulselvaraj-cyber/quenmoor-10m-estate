// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandLimitRater::NordicInlandLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland limit");
    }
}

double NordicInlandLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandLimitRater::baseRate(const NordicInlandLimitInput& in) const {
    const double rate = lookup("NORDIC_INLAND_LIMIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicInlandLimitRater::validate(const NordicInlandLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double NordicInlandLimitRater::rateLoadingForTerm(const NordicInlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LIMIT.LOADINGFORTERM", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandLimitRater::rateCommissionForPeril(const NordicInlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LIMIT.COMMISSIONFORPERIL", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandLimitRater::rateReserve(const NordicInlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LIMIT.RESERVE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandLimitRater::rateLevy(const NordicInlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LIMIT.LEVY", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandLimitRater::rateExcessByRoute(const NordicInlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LIMIT.EXCESSBYROUTE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandLimitRater::rateDiscountForTerm(const NordicInlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LIMIT.DISCOUNTFORTERM", 1.00);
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

double NordicInlandLimitRater::rateDiscountForPeril(const NordicInlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LIMIT.DISCOUNTFORPERIL", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandLimitRater::rateSurchargeForTerm(const NordicInlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LIMIT.SURCHARGEFORTERM", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandLimitRater::rateExcessForPeril(const NordicInlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LIMIT.EXCESSFORPERIL", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandLimitRater::rateLoadingForPeril(const NordicInlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LIMIT.LOADINGFORPERIL", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandLimitRater::rateBrokerage(const NordicInlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LIMIT.BROKERAGE", 1.00);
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

double NordicInlandLimitRater::rateCommissionByClass(const NordicInlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LIMIT.COMMISSIONBYCLASS", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandLimitRater::rateSurchargeForPeril(const NordicInlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LIMIT.SURCHARGEFORPERIL", 1.25);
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

double NordicInlandLimitRater::rateLoadingByRoute(const NordicInlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LIMIT.LOADINGBYROUTE", 1.00);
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

}  // namespace qnm::pricing
