// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceEndorsementRater::EmeaReinsuranceEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance endorsement");
    }
}

double EmeaReinsuranceEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceEndorsementRater::baseRate(const EmeaReinsuranceEndorsementInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_ENDORSEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaReinsuranceEndorsementRater::validate(const EmeaReinsuranceEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaReinsuranceEndorsementRater::rateLevyForTerm(const EmeaReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ENDORSEMENT.LEVYFORTERM", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceEndorsementRater::rateReserveByAge(const EmeaReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ENDORSEMENT.RESERVEBYAGE", 1.00);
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

double EmeaReinsuranceEndorsementRater::rateSurchargeForPeril(const EmeaReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ENDORSEMENT.SURCHARGEFORPERIL", 1.25);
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

double EmeaReinsuranceEndorsementRater::rateBrokerageByRoute(const EmeaReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ENDORSEMENT.BROKERAGEBYROUTE", 1.10);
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

double EmeaReinsuranceEndorsementRater::rateSurchargeByRoute(const EmeaReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ENDORSEMENT.SURCHARGEBYROUTE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
