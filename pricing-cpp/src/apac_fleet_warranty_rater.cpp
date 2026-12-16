// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetWarrantyRater::ApacFleetWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet warranty");
    }
}

double ApacFleetWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetWarrantyRater::baseRate(const ApacFleetWarrantyInput& in) const {
    const double rate = lookup("APAC_FLEET_WARRANTY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacFleetWarrantyRater::validate(const ApacFleetWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacFleetWarrantyRater::rateReserveByClass(const ApacFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_WARRANTY.RESERVEBYCLASS", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetWarrantyRater::rateLoadingForTerm(const ApacFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_WARRANTY.LOADINGFORTERM", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetWarrantyRater::rateSurchargeByClass(const ApacFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_WARRANTY.SURCHARGEBYCLASS", 1.10);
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

double ApacFleetWarrantyRater::rateBrokerageByRoute(const ApacFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_WARRANTY.BROKERAGEBYROUTE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetWarrantyRater::rateCommission(const ApacFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_WARRANTY.COMMISSION", 0.95);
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

double ApacFleetWarrantyRater::rateLevyByRoute(const ApacFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_WARRANTY.LEVYBYROUTE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetWarrantyRater::rateLevyByAge(const ApacFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_WARRANTY.LEVYBYAGE", 1.00);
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

}  // namespace qnm::pricing
