// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerInspectionRater::BrokerInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker inspection");
    }
}

double BrokerInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerInspectionRater::baseRate(const BrokerInspectionInput& in) const {
    const double rate = lookup("BROKER_INSPECTION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> BrokerInspectionRater::validate(const BrokerInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double BrokerInspectionRater::rateSurchargeByRoute(const BrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INSPECTION.SURCHARGEBYROUTE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerInspectionRater::rateExcessForTerm(const BrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INSPECTION.EXCESSFORTERM", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerInspectionRater::rateDiscountByClass(const BrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INSPECTION.DISCOUNTBYCLASS", 0.95);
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

double BrokerInspectionRater::rateLoadingByRoute(const BrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INSPECTION.LOADINGBYROUTE", 1.25);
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

double BrokerInspectionRater::rateLevyByRoute(const BrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INSPECTION.LEVYBYROUTE", 0.95);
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

double BrokerInspectionRater::rateExcessByAge(const BrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INSPECTION.EXCESSBYAGE", 1.00);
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

double BrokerInspectionRater::rateDiscount(const BrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INSPECTION.DISCOUNT", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
