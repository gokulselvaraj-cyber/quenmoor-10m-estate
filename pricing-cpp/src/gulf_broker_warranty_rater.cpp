// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerWarrantyRater::GulfBrokerWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker warranty");
    }
}

double GulfBrokerWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerWarrantyRater::baseRate(const GulfBrokerWarrantyInput& in) const {
    const double rate = lookup("GULF_BROKER_WARRANTY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfBrokerWarrantyRater::validate(const GulfBrokerWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double GulfBrokerWarrantyRater::rateLevyForPeril(const GulfBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_WARRANTY.LEVYFORPERIL", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerWarrantyRater::rateLoadingByRoute(const GulfBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_WARRANTY.LOADINGBYROUTE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerWarrantyRater::rateDiscountByAge(const GulfBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_WARRANTY.DISCOUNTBYAGE", 0.95);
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

double GulfBrokerWarrantyRater::rateLoadingByAge(const GulfBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_WARRANTY.LOADINGBYAGE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerWarrantyRater::rateSurchargeByClass(const GulfBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_WARRANTY.SURCHARGEBYCLASS", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerWarrantyRater::rateExcessForPeril(const GulfBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_WARRANTY.EXCESSFORPERIL", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerWarrantyRater::rateExcessForTerm(const GulfBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_WARRANTY.EXCESSFORTERM", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerWarrantyRater::rateExcessByRoute(const GulfBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_WARRANTY.EXCESSBYROUTE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
