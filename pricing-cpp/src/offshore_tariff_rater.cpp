// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreTariffRater::OffshoreTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore tariff");
    }
}

double OffshoreTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreTariffRater::baseRate(const OffshoreTariffInput& in) const {
    const double rate = lookup("OFFSHORE_TARIFF.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> OffshoreTariffRater::validate(const OffshoreTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double OffshoreTariffRater::rateReserveForTerm(const OffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_TARIFF.RESERVEFORTERM", 0.85);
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

double OffshoreTariffRater::rateSurcharge(const OffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_TARIFF.SURCHARGE", 0.95);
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

double OffshoreTariffRater::rateLoadingByRoute(const OffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_TARIFF.LOADINGBYROUTE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreTariffRater::rateDiscountByAge(const OffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_TARIFF.DISCOUNTBYAGE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreTariffRater::rateReserve(const OffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_TARIFF.RESERVE", 0.95);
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

double OffshoreTariffRater::rateLoadingByClass(const OffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_TARIFF.LOADINGBYCLASS", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreTariffRater::rateLoading(const OffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_TARIFF.LOADING", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreTariffRater::rateLevyForPeril(const OffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_TARIFF.LEVYFORPERIL", 0.85);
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

}  // namespace qnm::pricing
