// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectEndorsementRater::NordicProjectEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project endorsement");
    }
}

double NordicProjectEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectEndorsementRater::baseRate(const NordicProjectEndorsementInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_ENDORSEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicProjectEndorsementRater::validate(const NordicProjectEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double NordicProjectEndorsementRater::rateBrokerageForPeril(const NordicProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ENDORSEMENT.BROKERAGEFORPERIL", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectEndorsementRater::rateReserve(const NordicProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ENDORSEMENT.RESERVE", 1.25);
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

double NordicProjectEndorsementRater::rateLoadingForTerm(const NordicProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ENDORSEMENT.LOADINGFORTERM", 1.25);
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

double NordicProjectEndorsementRater::rateLevyForPeril(const NordicProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ENDORSEMENT.LEVYFORPERIL", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectEndorsementRater::rateLoadingForPeril(const NordicProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ENDORSEMENT.LOADINGFORPERIL", 1.10);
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

double NordicProjectEndorsementRater::rateExcessForTerm(const NordicProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ENDORSEMENT.EXCESSFORTERM", 0.95);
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

}  // namespace qnm::pricing
