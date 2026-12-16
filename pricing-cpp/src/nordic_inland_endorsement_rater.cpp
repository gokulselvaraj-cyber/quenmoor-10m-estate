// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandEndorsementRater::NordicInlandEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland endorsement");
    }
}

double NordicInlandEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandEndorsementRater::baseRate(const NordicInlandEndorsementInput& in) const {
    const double rate = lookup("NORDIC_INLAND_ENDORSEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicInlandEndorsementRater::validate(const NordicInlandEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicInlandEndorsementRater::rateLoadingForTerm(const NordicInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_ENDORSEMENT.LOADINGFORTERM", 1.10);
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

double NordicInlandEndorsementRater::rateLevyForTerm(const NordicInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_ENDORSEMENT.LEVYFORTERM", 1.25);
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

double NordicInlandEndorsementRater::rateSurchargeForPeril(const NordicInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_ENDORSEMENT.SURCHARGEFORPERIL", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandEndorsementRater::rateBrokerageByAge(const NordicInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_ENDORSEMENT.BROKERAGEBYAGE", 1.10);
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

double NordicInlandEndorsementRater::rateSurchargeByClass(const NordicInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_ENDORSEMENT.SURCHARGEBYCLASS", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
