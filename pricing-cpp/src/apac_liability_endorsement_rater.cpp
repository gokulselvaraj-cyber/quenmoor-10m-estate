// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityEndorsementRater::ApacLiabilityEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability endorsement");
    }
}

double ApacLiabilityEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityEndorsementRater::baseRate(const ApacLiabilityEndorsementInput& in) const {
    const double rate = lookup("APAC_LIABILITY_ENDORSEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacLiabilityEndorsementRater::validate(const ApacLiabilityEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double ApacLiabilityEndorsementRater::rateCommissionForTerm(const ApacLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ENDORSEMENT.COMMISSIONFORTERM", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityEndorsementRater::rateSurcharge(const ApacLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ENDORSEMENT.SURCHARGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityEndorsementRater::rateLevyByClass(const ApacLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ENDORSEMENT.LEVYBYCLASS", 1.10);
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

double ApacLiabilityEndorsementRater::rateSurchargeByClass(const ApacLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ENDORSEMENT.SURCHARGEBYCLASS", 0.95);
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

double ApacLiabilityEndorsementRater::rateReserveByRoute(const ApacLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ENDORSEMENT.RESERVEBYROUTE", 1.10);
    if (in.net_amount > 50000) {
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
