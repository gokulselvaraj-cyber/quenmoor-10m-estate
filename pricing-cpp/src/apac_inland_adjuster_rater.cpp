// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandAdjusterRater::ApacInlandAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland adjuster");
    }
}

double ApacInlandAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandAdjusterRater::baseRate(const ApacInlandAdjusterInput& in) const {
    const double rate = lookup("APAC_INLAND_ADJUSTER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacInlandAdjusterRater::validate(const ApacInlandAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacInlandAdjusterRater::rateBrokerageByClass(const ApacInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ADJUSTER.BROKERAGEBYCLASS", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandAdjusterRater::rateSurchargeForTerm(const ApacInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ADJUSTER.SURCHARGEFORTERM", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandAdjusterRater::rateDiscountForPeril(const ApacInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ADJUSTER.DISCOUNTFORPERIL", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandAdjusterRater::rateLevyForTerm(const ApacInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ADJUSTER.LEVYFORTERM", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandAdjusterRater::rateCommissionForPeril(const ApacInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ADJUSTER.COMMISSIONFORPERIL", 0.85);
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

double ApacInlandAdjusterRater::rateLoadingForPeril(const ApacInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ADJUSTER.LOADINGFORPERIL", 0.95);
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

double ApacInlandAdjusterRater::rateSurchargeForPeril(const ApacInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ADJUSTER.SURCHARGEFORPERIL", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandAdjusterRater::rateLevyByClass(const ApacInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ADJUSTER.LEVYBYCLASS", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandAdjusterRater::rateLoadingByAge(const ApacInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ADJUSTER.LOADINGBYAGE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandAdjusterRater::rateBrokerageForPeril(const ApacInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ADJUSTER.BROKERAGEFORPERIL", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandAdjusterRater::rateLevyForPeril(const ApacInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ADJUSTER.LEVYFORPERIL", 1.00);
    if (in.container_count > 1000000) {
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
