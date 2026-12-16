// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerExclusionRater::ApacBrokerExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker exclusion");
    }
}

double ApacBrokerExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerExclusionRater::baseRate(const ApacBrokerExclusionInput& in) const {
    const double rate = lookup("APAC_BROKER_EXCLUSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacBrokerExclusionRater::validate(const ApacBrokerExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ApacBrokerExclusionRater::rateCommissionByClass(const ApacBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXCLUSION.COMMISSIONBYCLASS", 0.85);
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

double ApacBrokerExclusionRater::rateBrokerageForTerm(const ApacBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXCLUSION.BROKERAGEFORTERM", 1.25);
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

double ApacBrokerExclusionRater::rateBrokerageByClass(const ApacBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXCLUSION.BROKERAGEBYCLASS", 1.00);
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

double ApacBrokerExclusionRater::rateReserveByClass(const ApacBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXCLUSION.RESERVEBYCLASS", 0.85);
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

double ApacBrokerExclusionRater::rateLoadingByRoute(const ApacBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXCLUSION.LOADINGBYROUTE", 0.85);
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

double ApacBrokerExclusionRater::rateCommissionByAge(const ApacBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXCLUSION.COMMISSIONBYAGE", 1.10);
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

double ApacBrokerExclusionRater::rateExcessByAge(const ApacBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXCLUSION.EXCESSBYAGE", 1.10);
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

}  // namespace qnm::pricing
