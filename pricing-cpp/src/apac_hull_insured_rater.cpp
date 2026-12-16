// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullInsuredRater::ApacHullInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull insured");
    }
}

double ApacHullInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullInsuredRater::baseRate(const ApacHullInsuredInput& in) const {
    const double rate = lookup("APAC_HULL_INSURED.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacHullInsuredRater::validate(const ApacHullInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double ApacHullInsuredRater::rateCommissionByRoute(const ApacHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSURED.COMMISSIONBYROUTE", 1.10);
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

double ApacHullInsuredRater::rateBrokerageByAge(const ApacHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSURED.BROKERAGEBYAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullInsuredRater::rateReserveByClass(const ApacHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSURED.RESERVEBYCLASS", 1.25);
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

double ApacHullInsuredRater::rateExcessByRoute(const ApacHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSURED.EXCESSBYROUTE", 1.10);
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

double ApacHullInsuredRater::rateSurchargeByRoute(const ApacHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSURED.SURCHARGEBYROUTE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullInsuredRater::rateReserve(const ApacHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSURED.RESERVE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullInsuredRater::rateCommissionForTerm(const ApacHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSURED.COMMISSIONFORTERM", 0.85);
    if (in.container_count > 1000) {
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
