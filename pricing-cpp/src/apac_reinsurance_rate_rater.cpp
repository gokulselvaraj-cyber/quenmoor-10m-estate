// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceRateRater::ApacReinsuranceRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance rate");
    }
}

double ApacReinsuranceRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceRateRater::baseRate(const ApacReinsuranceRateInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_RATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacReinsuranceRateRater::validate(const ApacReinsuranceRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double ApacReinsuranceRateRater::rateLevyByRoute(const ApacReinsuranceRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RATE.LEVYBYROUTE", 1.00);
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

double ApacReinsuranceRateRater::rateCommissionForPeril(const ApacReinsuranceRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RATE.COMMISSIONFORPERIL", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceRateRater::rateDiscountForPeril(const ApacReinsuranceRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RATE.DISCOUNTFORPERIL", 1.25);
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

double ApacReinsuranceRateRater::rateBrokerageByClass(const ApacReinsuranceRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RATE.BROKERAGEBYCLASS", 1.10);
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

double ApacReinsuranceRateRater::rateLoadingByClass(const ApacReinsuranceRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RATE.LOADINGBYCLASS", 1.10);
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

double ApacReinsuranceRateRater::rateReserveByRoute(const ApacReinsuranceRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RATE.RESERVEBYROUTE", 1.25);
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

double ApacReinsuranceRateRater::rateDiscountByAge(const ApacReinsuranceRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RATE.DISCOUNTBYAGE", 1.00);
    if (in.line_count > 50000) {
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
