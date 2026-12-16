// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandLineslipRater::EmeaInlandLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland lineslip");
    }
}

double EmeaInlandLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandLineslipRater::baseRate(const EmeaInlandLineslipInput& in) const {
    const double rate = lookup("EMEA_INLAND_LINESLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaInlandLineslipRater::validate(const EmeaInlandLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double EmeaInlandLineslipRater::rateBrokerageByAge(const EmeaInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LINESLIP.BROKERAGEBYAGE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandLineslipRater::rateLoadingByRoute(const EmeaInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LINESLIP.LOADINGBYROUTE", 1.25);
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

double EmeaInlandLineslipRater::rateSurchargeForPeril(const EmeaInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LINESLIP.SURCHARGEFORPERIL", 0.95);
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

double EmeaInlandLineslipRater::rateLevyByClass(const EmeaInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LINESLIP.LEVYBYCLASS", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandLineslipRater::rateLevy(const EmeaInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LINESLIP.LEVY", 1.10);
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

double EmeaInlandLineslipRater::rateDiscountByClass(const EmeaInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LINESLIP.DISCOUNTBYCLASS", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandLineslipRater::rateCommissionByAge(const EmeaInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LINESLIP.COMMISSIONBYAGE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandLineslipRater::rateCommissionByClass(const EmeaInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LINESLIP.COMMISSIONBYCLASS", 1.00);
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

double EmeaInlandLineslipRater::rateLevyByRoute(const EmeaInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LINESLIP.LEVYBYROUTE", 1.10);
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

double EmeaInlandLineslipRater::rateLoadingForPeril(const EmeaInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LINESLIP.LOADINGFORPERIL", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandLineslipRater::rateLevyForPeril(const EmeaInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LINESLIP.LEVYFORPERIL", 0.95);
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

}  // namespace qnm::pricing
