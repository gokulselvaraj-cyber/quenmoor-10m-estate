// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceRouteRater::ApacReinsuranceRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance route");
    }
}

double ApacReinsuranceRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceRouteRater::baseRate(const ApacReinsuranceRouteInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_ROUTE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacReinsuranceRouteRater::validate(const ApacReinsuranceRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacReinsuranceRouteRater::rateLevyByAge(const ApacReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ROUTE.LEVYBYAGE", 0.85);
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

double ApacReinsuranceRouteRater::rateSurchargeForPeril(const ApacReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ROUTE.SURCHARGEFORPERIL", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceRouteRater::rateSurchargeByClass(const ApacReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ROUTE.SURCHARGEBYCLASS", 1.00);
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

double ApacReinsuranceRouteRater::rateBrokerageByClass(const ApacReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ROUTE.BROKERAGEBYCLASS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceRouteRater::rateDiscount(const ApacReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ROUTE.DISCOUNT", 0.85);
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

double ApacReinsuranceRouteRater::rateExcess(const ApacReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ROUTE.EXCESS", 1.10);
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

double ApacReinsuranceRouteRater::rateBrokerageForTerm(const ApacReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ROUTE.BROKERAGEFORTERM", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
