// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerExclusionRater::EmeaBrokerExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker exclusion");
    }
}

double EmeaBrokerExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerExclusionRater::baseRate(const EmeaBrokerExclusionInput& in) const {
    const double rate = lookup("EMEA_BROKER_EXCLUSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaBrokerExclusionRater::validate(const EmeaBrokerExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double EmeaBrokerExclusionRater::rateExcessForTerm(const EmeaBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_EXCLUSION.EXCESSFORTERM", 1.00);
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

double EmeaBrokerExclusionRater::rateLevyByClass(const EmeaBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_EXCLUSION.LEVYBYCLASS", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerExclusionRater::rateBrokerageByAge(const EmeaBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_EXCLUSION.BROKERAGEBYAGE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerExclusionRater::rateSurchargeByRoute(const EmeaBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_EXCLUSION.SURCHARGEBYROUTE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerExclusionRater::rateBrokerageForTerm(const EmeaBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_EXCLUSION.BROKERAGEFORTERM", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerExclusionRater::rateExcessByClass(const EmeaBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_EXCLUSION.EXCESSBYCLASS", 1.25);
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

double EmeaBrokerExclusionRater::rateBrokerageForPeril(const EmeaBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_EXCLUSION.BROKERAGEFORPERIL", 1.10);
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

double EmeaBrokerExclusionRater::rateLoadingByAge(const EmeaBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_EXCLUSION.LOADINGBYAGE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
