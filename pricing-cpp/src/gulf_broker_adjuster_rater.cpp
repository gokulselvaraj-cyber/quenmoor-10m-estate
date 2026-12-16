// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerAdjusterRater::GulfBrokerAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker adjuster");
    }
}

double GulfBrokerAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerAdjusterRater::baseRate(const GulfBrokerAdjusterInput& in) const {
    const double rate = lookup("GULF_BROKER_ADJUSTER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfBrokerAdjusterRater::validate(const GulfBrokerAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double GulfBrokerAdjusterRater::rateCommissionForPeril(const GulfBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ADJUSTER.COMMISSIONFORPERIL", 1.00);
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

double GulfBrokerAdjusterRater::rateExcessByAge(const GulfBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ADJUSTER.EXCESSBYAGE", 1.00);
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

double GulfBrokerAdjusterRater::rateSurchargeByAge(const GulfBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ADJUSTER.SURCHARGEBYAGE", 0.85);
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

double GulfBrokerAdjusterRater::rateLevyByClass(const GulfBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ADJUSTER.LEVYBYCLASS", 1.00);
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

double GulfBrokerAdjusterRater::rateReserveForTerm(const GulfBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ADJUSTER.RESERVEFORTERM", 1.10);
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

double GulfBrokerAdjusterRater::rateDiscountByAge(const GulfBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ADJUSTER.DISCOUNTBYAGE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerAdjusterRater::rateExcessByRoute(const GulfBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ADJUSTER.EXCESSBYROUTE", 0.95);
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

double GulfBrokerAdjusterRater::rateExcessByClass(const GulfBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ADJUSTER.EXCESSBYCLASS", 1.00);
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

double GulfBrokerAdjusterRater::rateCommissionByRoute(const GulfBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ADJUSTER.COMMISSIONBYROUTE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerAdjusterRater::rateBrokerageByAge(const GulfBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ADJUSTER.BROKERAGEBYAGE", 0.95);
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

}  // namespace qnm::pricing
